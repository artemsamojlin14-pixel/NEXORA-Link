# NEXORA Link roadmap

## Phase 0 — project foundation
- [x] Create project README and define honest capability claims.
- [x] Select and verify a reproducible PS3 homebrew toolchain in GitHub Actions.
- [x] Build a minimal ELF and package it as a PKG in CI (2026-12-30).
- [ ] Confirm the PKG launches on the target PS3 running HEN.

## Phase 1 — PS3 application shell
- [x] Create the first NEXORA Link PS3 application shell (physical HEN launch still unverified).
- [ ] Add a status screen for console, network, and service state.
- [ ] Add settings persistence only after the underlying options exist.

## Phase 2 — networking
- [ ] Implement local network discovery with an explicit manual-IP fallback.
- [ ] Add connection diagnostics and clear error reporting.
- [ ] Validate file transfer independently from streaming.

## Phase 3 — media features
- [ ] Prototype PS3-to-iPhone media streaming against a documented receiver protocol.
- [ ] Prototype iPhone-to-PS3 file transfer.
- [ ] Investigate screen mirroring as a separate protocol and compatibility project.
- [ ] Measure latency, resolution, frame rate, and audio/video synchronization on real devices.

## Phase 4 — game streaming research
- [ ] Determine whether a real PS3 Remote Play-compatible protocol can be implemented and tested.
- [ ] Do not advertise GTA V gameplay streaming or touch controls until verified on a real PS3 and iPhone.

## Acceptance rules
- Every feature must have a reproducible test and a documented result.
- A successful compile is not proof that a PKG launches on HEN.
- A mock server is not proof of compatibility with a real PS3.
- Settings must change actual transport behavior; no decorative or nonfunctional controls.
