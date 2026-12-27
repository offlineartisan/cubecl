# Flow Ledger: `tracel-ai/cubecl`

## Baseline
- **Base commit:** `upstream/main` @ `ffcd704b8805329dd3a2db234c4aecbf9fa73afb`
- **Toolchain:** `rustc 1.101.0 (4fe83d837 2026-12-22)`, `cargo 1.101.0 (6b5fa4792 2026-12-16)`
- **CPU / OS:** AMD Ryzen 9 7900X3D 12-Core Processor, x86-64 Linux
- **Baseline test:** `cargo test --manifest-path Cargo.toml -p cubecl-common --lib -j4 float` -> `13 passed; 0 failed`

## Rattle Proofs (`rattle_opt/`, branch `rattle-opt`)
- **Crates:** `//base:cubecl_base`, `//opt:cubecl_opt`, `//:cubecl_bridge`
- **Properties:** `#![targets("x86_64-linux")]`, `#![total]`, `proved = True`, `0` axioms, `0` `unsafe` blocks, `0` `unproved`, `0` duplicates of `@rattle_dsp_proofs//dsp_core` (`dup_scan.py --min 2`).
- **Proof summary:**
  - `cubecl_base::fp4_to_f64_base`: proves the branchy upstream bit-decode satisfies `to_bits result ≡ fp4_to_f64_bits_spec fp4_bits` for all 256 `u8` inputs (exhaustive 4-case denormal + 12-case normal split, including `NotNan` for the normal multiplication and `-0.0` = `0x8000_0000_0000_0000` at code `0x8`).
  - `cubecl_opt::fp4_to_f64_opt`: proves the 16-entry `const [f64; 16]` LUT indexed by `(fp4_bits & 0x0F) as usize` satisfies the exact same contract `to_bits result ≡ fp4_to_f64_bits_spec fp4_bits` for all 256 `u8` inputs (exhaustive 16-entry check + `bit_and_two_pow_sub_one 4`).
  - `cubecl_base::fp4_to_f64_batch_base` and `cubecl_opt::fp4_to_f64_batch_opt`: prove slice batch equivalence element-wise with termination measure `length src - i`.
- **Bazel verification:**
  - `bazel test --disk_cache="$HOME/.cache/rattle-bazel-disk-cache" --jobs=4 --nocache_test_results //base/... //opt/...` -> `2 out of 2 tests pass` (`cubecl_base_test`, `cubecl_opt_test`).
  - `bazel build --disk_cache="$HOME/.cache/rattle-bazel-disk-cache" --jobs=4 //:cubecl_bridge //:libcubecl_rattle.so` -> succeeded.
  - `objdump -d build/libcubecl_rattle.so`: only 2 `ud2` instructions total, both in runtime stubs (`_overflow`, `_panic`), 0 in kernels.
- **C FFI parity harness:** `harness/test_rattle_ffi.c` linked against `libcubecl_rattle.so` -> `FFI parity OK: all 256 uint8_t inputs match base, opt, and expected IEEE-754 bits (including -0.0).`
- **Rattle planted-bug check:** Replaced `-0.0_f64` with `0.0_f64` at index 8 of `FP4_TO_F64_LUT` in `opt/src/lib.rt`. `bazel build //opt:cubecl_opt` failed with `expected type to_bits v ≡ fp4_to_f64_bits_spec 8, but this has type to_bits v ≡ 0` (`9223372036854775808` vs `0`). Restored and verified green rebuild.
