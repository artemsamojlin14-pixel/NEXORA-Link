# NEXORA Link roadmap

## Phase 0 — project foundation
- [x] Reproducible PS3DEV build workflow and PKG packaging.
- [x] PS3 application shell and DualShock 3 navigation.
- [x] First physical launch and visible menu confirmed by user.

## Phase 1 — iPhone browser connectivity
- [x] Add PS3 HTTP listener on TCP port 8080.
- [x] Serve a mobile-friendly status page at `/`.
- [x] Expose a JSON status endpoint at `/api/status`.
- [ ] Verify Safari access from an iPhone on the same Wi-Fi network.
- [ ] Display the console's actual local IP address in the PS3 UI.

## Phase 2 — settings and file transfer
- [ ] Persist real application settings.
- [ ] Implement a safe file-transfer protocol with bounded file sizes and clear destination rules.
- [ ] Add progress, cancellation, and transfer error reporting.
- [ ] Verify transfers in both directions on actual devices.

## Phase 3 — media
- [ ] Select and implement a documented media streaming protocol.
- [ ] Add audio/video transport and synchronization.
- [ ] Measure latency, resolution, and frame rate on real devices.

## Phase 4 — game streaming research
- [ ] Evaluate feasibility of PS3 gameplay capture and transport.
- [ ] Investigate input forwarding and touch controls as a separate feature.
- [ ] Do not advertise GTA V remote play until tested on a real PS3 and iPhone.

## Acceptance rules
- A successful compile is not proof that a feature works on hardware.
- UI controls must not imply functionality that is not implemented.
- A mock endpoint is not proof of real device compatibility.
- Network services must report their actual status and shut down cleanly.
