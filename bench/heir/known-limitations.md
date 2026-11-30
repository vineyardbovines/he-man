# One-counter code generation

The pinned HEIR nightly fails to emit the one-counter workload. Both a scalar
frontend and a tensor<1xi64> frontend reach an unsupported rank-two decode:

~~~text
error: Only 1D tensors supported
%0 = openfhe.decode %pt : !pt -> tensor<1x1xi64>
~~~

This is a code-generation failure, not a speed measurement. It is excluded from
the timed sweep. The 64-counter workloads compile and execute successfully.
The generator retains the scalar one-counter attempt so this failure can be
reproduced with --rows 32 --lanes 1.
