# NEXORA Link

NEXORA Link is an early-stage PS3 homebrew project exploring connectivity between a PlayStation 3 running HEN and an iPhone.

## Current implementation

- A PSL1GHT-based PS3 application entry point.
- A native PS3 message-dialog startup screen that explicitly reports which services are not implemented.
- A reproducible GitHub Actions build using a pinned PS3DEV SDK archive and SHA-256 verification.
- **First CI build succeeded on 2026-12-30:** ELF, SELF, and PKG were generated and the PKG artifact was uploaded.

The successful CI build proves the project compiles and packages in the hosted build environment. It does **not** yet prove that the PKG installs or launches on a physical PS3 running HEN.

## Get the current PKG

Open the [successful GitHub Actions build](https://github.com/artemsamojlin14-pixel/NEXORA-Link/actions/runs/52750463226), scroll to **Artifacts**, and download **NEXORA-Link-PS3-PKG**. GitHub currently retains this artifact until 2027-01-13.

## Build

Push a change under `ps3/` or manually start **Build NEXORA Link for PS3** from the repository's Actions tab.

See [PS3 build notes](ps3/README.md) for details.

## Feature boundaries

- A PS3 PKG alone cannot provide an iPhone receiver/client; compatible software or built-in iOS support is required on the phone side.
- Screen mirroring, media-file transfer, and PS3-to-iPhone game/video streaming are separate features.
- Streaming, remote play, touch controls, and mirroring are not implemented or claimed.
- Resolution, frame rate, latency, and compatibility will be documented only after testing on real devices.
