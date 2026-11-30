# HEIR compatibility with OpenFHE dev

Pinned HEIR nightly-2026.11.29, OpenFHE dev 4dccf55202810278186b86e23f95a110e274ab14,
on Apple M4 Pro macOS ARM64. All four paths use the same unmodified upstream
OpenFHE build and its default RNG. This isolates API/compiler/parameter choices;
it does not compare HE-MAN's optional RNG adapter against default HEIR.

Three independent keys × nine timed samples × four paths × three workloads:
324 verified timed outputs, plus boundary checks and warmups. The generated
source is unchanged by the dependency upgrade.

| Workload | HE-MAN speedup over default HEIR | HE-MAN speedup over tuned HEIR |
| --- | ---: | ---: |
| r128-l64 | 4.396× | 1.005× |
| r32-l1024 | 4.329× | 0.991× |
| r32-l64 | 4.398× | 1.003× |

HE-MAN and equally tuned HEIR are effectively tied. The improvement over HEIR's
default context comes from the documented addition-only parameter selection,
not a compiler-overhead claim. Ratios are medians of per-key ratios.

Reproduce after setup:

```sh
python3 scripts/benchmark-counters.py --output results/dev-heir-repeat
```

[Workload, timing boundaries and parameter rationale](../../bench/heir/counters.md).
Raw JSON includes compilation commands, source hashes, dependencies, samples and
runtime parameter checks. Key/context creation and compilation are outside the
end-to-end timer.
