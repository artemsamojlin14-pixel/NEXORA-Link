# NEXORA Link

NEXORA Link is a PS3 homebrew dashboard focused on the planned iPhone-to-PS3 screen mirroring feature.

## Included in this build

- PS3 dashboard with two sections: **iPhone Screen Mirror** and **Settings**.
- Local HTTP diagnostics service on TCP port 8080.
- Network address and service status shown in the console UI.
- Minimal iPhone-friendly diagnostic page.

## Important AirPlay status

The AirPlay receiver is **not implemented**. This build does not appear as an AirPlay destination in iPhone Control Center and cannot receive iPhone screen video. The HTTP page is only a network diagnostic; it is not screen mirroring.

Real iPhone screen mirroring requires implementing an AirPlay receiver, including service discovery and the relevant media/session protocols. A successful CI build verifies compilation and packaging, not AirPlay functionality.

## Build and install

Open the [GitHub Actions page](https://github.com/artemsamojlin14-pixel/NEXORA-Link/actions), choose the latest successful **Build NEXORA Link for PS3** run, and download the `NEXORA-Link-PS3-PKG` artifact. Test the resulting PKG on PS3 HEN.
