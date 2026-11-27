# RaioForge (RF) — Modular C++ & Rust UE 5.7 Construction & Drywall Sandbox

Built by **Shane Bennett** ([raioix.com](https://raioix.com)) — pairing 8 years of real commercial/residential drywall, metal framing, and spray-rig experience with **Unreal Engine 5.7 C++** and a deterministic **Rust FFI geometry & material estimation core**.

## Architecture

- **`rust-framing-core/`**: Zero-dependency Rust library (`cdylib` + `rlib`) computing metal stud spacing (`16"` / `24"` OC), 4x8 / 4x12 gypsum sheet layout, mud/tape waste factors, and laser-level plane intersections exposed over a clean C ABI.
- **`unreal-plugin/Source/RaioForge/`**: Unreal Engine 5.7 C++ gameplay module (`URaioForgeSubsystem`, `ADrywallToolActor`) binding the Rust solver into interactive placement and finishing traces.

## Verify Rust Core

```bash
cd rust-framing-core
cargo test
```
