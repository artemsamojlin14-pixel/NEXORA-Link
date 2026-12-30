# NEXORA Link

NEXORA Link is a PS3 homebrew project exploring local-network connectivity between a PlayStation 3 running HEN and an iPhone browser.

## Current implementation

- PSL1GHT-based PS3 application with a DualShock 3 dashboard.
- Five dashboard sections: XMB Stream, Game Stream, Media Transfer, Settings, and iPhone Web Link.
- A small HTTP status panel served by the PS3 on TCP port 8080. The iPhone and PS3 must be on the same local network.
- `GET /` serves the browser panel; `GET /api/status` returns JSON service status.
- Reproducible GitHub Actions build using a pinned PS3DEV SDK archive and SHA-256 verification.

## iPhone browser panel

1. Connect the PS3 and iPhone to the same Wi-Fi network.
2. Find the PS3's local IP address in the console's network settings.
3. Open `http://PS3-IP:8080` in Safari, replacing `PS3-IP` with that address.
4. The panel confirms that the iPhone can reach the PS3 HTTP service.

The panel is an initial connectivity milestone. It does **not** yet transfer files or stream video/audio.

## Build and install

Open the repository's [Actions page](https://github.com/artemsamojlin14-pixel/NEXORA-Link/actions), choose the latest successful **Build NEXORA Link for PS3** run, and download the `NEXORA-Link-PS3-PKG` artifact.

A successful CI build proves compilation and packaging only. Each new build still needs a real-console test on PS3 HEN.

## Feature boundaries

- The HTTP status page is implemented; media transfer is not.
- XMB/game video streaming, audio streaming, touch controls, and screen mirroring are not implemented.
- Safari is the intended first iPhone client; no separate iOS app is required for the simple status panel.
- Resolution, frame rate, latency, and compatibility will be documented only after real-device testing.
