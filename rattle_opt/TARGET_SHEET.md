# Target Sheet: `tracel-ai/cubecl`

## Repository & Governance
- **Upstream:** `https://github.com/tracel-ai/cubecl` (`main` @ `ffcd704b8805329dd3a2db234c4aecbf9fa73afb`)
- **Workspace license:** `MIT OR Apache-2.0` (`Cargo.toml:11`)
- **Target file license:** `MIT` (`crates/cubecl-common/src/float/fp4/cvt.rs:1-21`, copied from `float4` 0.2.0, Copyright (c) 2024 Eric Buehler)
- **CLA / DCO:** None detected in `CONTRIBUTING.md`
- **AI policy:** No AI ban in `CONTRIBUTING.md`
- **PR base branch:** `main`
- **PR template:** `.github/pull_request_template.md` asks to validate against `cubek` and `burn` when changing APIs/behavior; this patch changes only the internal `pub(crate)` function `fp4_to_f64` with identical IEEE-754 outputs for all 256 `u8` inputs.
- **Edition / MSRV:** Rust edition 2024, MSRV 1.95 (local toolchain: `rustc 1.101.0`, `cargo 1.101.0`)
- **Formatter / lints:** `cargo fmt --check`, `cargo clippy` (`doc_markdown = "warn"`, `warnings = "warn"`)
- **Open PRs to avoid:** `#2634` (DataflowSolver), `#2633` (f64 log1p polyfill), `#2610` (cpu thread-pool), `#2608` (plane_reduce), `#2607` (WGSL 64-bit reverse_bits), `#2638` (packed lines).

## Target Kernel
- **File & lines:** `crates/cubecl-common/src/float/fp4/cvt.rs:118-145`
- **Symbol:** `pub(crate) fn fp4_to_f64(fp4_bits: u8) -> f64`
- **Callers:** `e2m1::to_f64(self) -> f64` (`crates/cubecl-common/src/float/fp4/fp4_e2m1.rs:86`), which also feeds `e2m1::to_f32(self) -> f32` (line 77), `Neg`, `Add`, `Sub`, `Mul`, `Div`, `ToPrimitive`, `Display`, and `Debug` impls for `e2m1` / `e2m1x2`.
- **Operation:** Decodes a 4-bit MXFP4 E2M1 value (sign bit 3, 2-bit exponent bias 1, 1-bit mantissa) from the low nibble of `fp4_bits` into an exact IEEE-754 `f64`, preserving `-0.0` (`0x8000_0000_0000_0000`) for code `0x8` and ignoring bits 4..7.
- **Contract regime:** `Regime A` (exact finite domain: 16 low-nibble patterns covering all 256 `u8` inputs, bit-exact `to_bits()` identity including `-0.0`).
- **Optimization:** Replace the branchy bit-extraction / shift / cast decode with a 16-entry `const [f64; 16]` lookup table indexed by `(fp4_bits & 0x0F) as usize`, making `fp4_to_f64` a `const fn`.
