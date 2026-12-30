# NEXORA Link

NEXORA Link is an early-stage PS3 homebrew project exploring connectivity between a PlayStation 3 running HEN and an iPhone.

## Current implementation

- A PSL1GHT-based PS3 application entry point.
- A native PS3 message-dialog startup screen that clearly reports which services are not implemented.
- A GitHub Actions workflow that downloads a pinned PS3DEV SDK release, verifies its SHA-256 checksum, and attempts to build ELF, SELF, and PKG outputs.

The build is not considered successful until the workflow completes and produces the package artifact. The app is not yet confirmed to launch on physical PS3 hardware.

## Build

Push a change under `ps3/` or manually start **Build NEXORA Link for PS3** from the repository's Actions tab. On success, download the `NEXORA-Link-PS3-PKG` artifact from that workflow run.

See [PS3 build notes](ps3/README.md) for details.

## Feature boundaries

- A PS3 PKG alone cannot provide an iPhone receiver/client; compatible software or built-in iOS support is required on the phone side.
- Screen mirroring, media-file transfer, and PS3-to-iPhone game/video streaming are separate features.
- Streaming, remote play, touch controls, and mirroring are not implemented or claimed.
- Resolution, frame rate, latency, and compatibility will be documented only after testing on real devices.
