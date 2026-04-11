### Warning: This isn't finished yet, and using it for serious purposes is not recommended.

# lean-cb-libpq

This project provides Lean 4 FFI bindings to the PostgreSQL C library (libpq). It was generated using [lean-c-bridge](https://github.com/hakanaras/lean-c-bridge) and currently serves mostly as a testing ground for the capabilities of that generator.

The bindings are low-level and unsafe, closely mirroring the C API of libpq. The only exception being that some functions are difficult to handle automatically and are therefore adapted in [libpq_surrogate.c](./libpq_surrogate.c) to be more FFI-friendly (e.g. `PQexecParams` and `PQconninfo`).

## Test

Also contained is a test suite that can be run with [run_test.sh](./run_test.sh) (after editing that file to set the correct paths and database connection parameters).