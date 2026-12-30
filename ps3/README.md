# PS3 application

This directory contains the first NEXORA Link PS3 application shell.

## Current behavior

The application initializes the PS3 RSX display and opens a native message dialog. The dialog confirms that the program started and explicitly reports that networking and media streaming are not enabled. It is a startup/packaging milestone, not the finished NEXORA Link interface.

## Build environment

The GitHub Actions workflow uses the PS3DEV Linux x86-64 release asset:

- Release: https://github.com/ps3dev/ps3dev/releases/tag/nightly-2026-12-28
- Archive SHA-256: `d0160b732a991568ea13f94b53b72c12f84fa0d8d29c58e26de9ecec2150c4d5`
- SDK project: https://github.com/ps3dev/ps3dev
- PSL1GHT project: https://github.com/ps3dev/PSL1GHT

The workflow pins the archive URL and checksum so the toolchain does not silently change between runs.

## Local build commands

With PS3DEV/PSL1GHT installed and configured:

```sh
export PS3DEV=/path/to/ps3dev
export PSL1GHT=$PS3DEV
export PATH="$PS3DEV/bin:$PS3DEV/ppu/bin:$PS3DEV/spu/bin:$PATH"

make clean
make pkg
```

The expected package output is `nexora_link.pkg` in this directory.

## Hardware validation still required

A successful CI package build does not prove that the package installs or launches on every PS3 HEN setup. Installation and launch must be tested on the target console before the roadmap marks that milestone complete.
