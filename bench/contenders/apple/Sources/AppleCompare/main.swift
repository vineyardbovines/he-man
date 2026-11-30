import Foundation
import HomomorphicEncryption

typealias Scheme = Bfv<UInt64>
func time(_ body: () throws -> Void) rethrows -> Double {
    let start = DispatchTime.now().uptimeNanoseconds
    try body()
    return Double(DispatchTime.now().uptimeNanoseconds - start) / 1_000_000
}
func require(_ ok: Bool, _ message: String) throws {
    if !ok { throw NSError(domain: message, code: 1) }
}
var options: [String: String] = [:]
let args = Array(CommandLine.arguments.dropFirst())
try require(args.count % 2 == 0, "Arguments must be option/value pairs")
for i in stride(from: 0, to: args.count, by: 2) { options[args[i]] = args[i + 1] }
let rows = Int(options["--rows"] ?? "32")!
let lanes = Int(options["--lanes"] ?? "1024")!
let samples = Int(options["--samples"] ?? "9")!
let trials = Int(options["--trials"] ?? "3")!
let ring = Int(options["--ring"] ?? "4096")!
let t = UInt64(options["--plain-modulus"] ?? "5308417")!
let q: UInt64
if let supplied = options["--coefficient-modulus"] { q = UInt64(supplied)! }
else { q = try UInt64.generatePrimes(significantBitCounts: [54], preferringSmall: false, nttDegree: ring)[0] }
try require((2...128).contains(rows) && (1...2048).contains(lanes) &&
            (1...31).contains(samples) && (1...10).contains(trials), "Unsupported dimensions")
try require(t > 2 * 65535 * UInt64(rows), "Plaintext modulus too small")
var timings: [String: [Double]] = ["encrypt_ms": [], "aggregate_ms": [], "decrypt_ms": [], "end_to_end_ms": []]
var setups: [Double] = []
var minimumNoise = Double.infinity
for trial in 0..<trials {
    let begin = DispatchTime.now().uptimeNanoseconds
    let parameters = try EncryptionParameters<Scheme>(
        polyDegree: ring, plaintextModulus: t, coefficientModuli: [q],
        errorStdDev: .stdDev32, securityLevel: .quantum128)
    let context = try Context(encryptionParameters: parameters)
    let key = try context.generateSecretKey()
    setups.append(Double(DispatchTime.now().uptimeNanoseconds - begin) / 1_000_000)
    var input = Array(repeating: Array(repeating: UInt64(0), count: lanes), count: rows)
    var expected = Array(repeating: UInt64(0), count: lanes)
    var state = UInt64(100 + trial)
    func setInput(_ mode: Int) {
        expected = Array(repeating: 0, count: lanes)
        for i in 0..<rows {
            for j in 0..<lanes {
                state = state &* 6364136223846793005 &+ 1442695040888963407
                let value: UInt64 = mode == 0 ? 0 : mode == 1 ? 65535 :
                    mode == 2 ? ((i+j) % 2 == 1 ? 65535 : 0) : (state >> 32) & 65535
                input[i][j] = value
                expected[j] += value
            }
        }
    }
    func run(_ record: Bool) throws {
        var enc = 0.0, add = 0.0, dec = 0.0
        var answer: [UInt64] = []
        var noise: Double?
        let total = try time {
            var ciphertexts: [Scheme.CanonicalCiphertext] = []
            ciphertexts.reserveCapacity(rows)
            enc = try time {
                for row in input {
                    let pt: Plaintext<Scheme, Coeff> = try context.encode(values: row, format: .simd)
                    ciphertexts.append(try pt.encrypt(using: key))
                }
            }
            var sum = ciphertexts[0]
            add = try time {
                for i in 1..<rows { try sum += ciphertexts[i] }
            }
            dec = try time {
                let pt = try sum.decrypt(using: key)
                let decoded: [UInt64] = try pt.decode(format: .simd)
                answer = Array(decoded.prefix(lanes))
            }
            if !record { noise = try sum.noiseBudget(using: key, variableTime: true) }
            // Keep cleanup in this measured scope, as in the C++ harness.
            withExtendedLifetime(ciphertexts) {}
        }
        try require(answer == expected, "Incorrect Apple BFV sum")
        if let noise {
            minimumNoise = min(minimumNoise, noise)
            try require(noise > 0, "Apple BFV noise budget exhausted")
        }
        if record {
            timings["encrypt_ms"]!.append(enc)
            timings["aggregate_ms"]!.append(add)
            timings["decrypt_ms"]!.append(dec)
            timings["end_to_end_ms"]!.append(total)
        }
    }
    for mode in 0..<4 { setInput(mode); try run(false) }
    for _ in 0..<samples { setInput(3); try run(true) }
    print("Apple symmetric BFV trial \(trial + 1): verified \(rows) x \(lanes)")
}
var data: [String: Any] = [
    "rows": rows, "lanes": lanes, "samples_per_key": samples, "key_trials": trials,
    "public_key_encryption": false, "threads": 1, "ring_dimension": ring,
    "plaintext_modulus": t, "ciphertext_prime": q, "ciphertext_modulus_bits": UInt64.bitWidth-q.leadingZeroBitCount,
    "security": "quantum128", "cross_module_optimization": true,
    "minimum_boundary_noise_budget_bits": minimumNoise, "setup_ms": setups,
    "apple": timings, "verified": true, "zero_maximum_alternating_verified": true
]
if let path = options["--json"] {
    let encoded = try JSONSerialization.data(withJSONObject: data, options: [.prettyPrinted, .sortedKeys])
    try encoded.write(to: URL(fileURLWithPath: path))
}
