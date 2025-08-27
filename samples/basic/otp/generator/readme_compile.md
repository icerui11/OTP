# Build and run (Docker, native 64-bit)

This sample builds and runs on the Zephyr native host simulator. Recent Zephyr versions use the `native_sim` board family; the 64‑bit variant is `native_sim/native/64` (supersedes `native_posix_64`).

Prerequisite: Docker installed.

## Quick start

1) Pull the Zephyr build image

```bash
docker pull ghcr.io/zephyrproject-rtos/zephyr-build:latest
```

2) Initialize a persistent west workspace for Zephyr (stored in `ext_zephyr_ws/`)

```bash
docker run --rm -v "$PWD/ext_zephyr_ws":/workdir \
  ghcr.io/zephyrproject-rtos/zephyr-build:latest \
  bash -lc '
    set -e
    cd /workdir
    west init -m https://github.com/zephyrproject-rtos/zephyr.git zephyr
    cd zephyr
    west update --narrow --fetch-opt=--depth=1
  '
```

3) Build the sample for 64‑bit native simulator

```bash
docker run --rm \
  -v "$PWD/ext_zephyr_ws":/workdir \
  -v "$PWD":/work \
  ghcr.io/zephyrproject-rtos/zephyr-build:latest \
  bash -lc '
    set -e
    export ZEPHYR_BASE=/workdir/zephyr/zephyr
    cmake -S /work/samples/basic/otp/generator -B /workdir/build -DBOARD=native_sim/native/64
    cmake --build /workdir/build -v
  '
```

4) Run the binary

```bash
docker run --rm \
  -v "$PWD/ext_zephyr_ws":/workdir \
  ghcr.io/zephyrproject-rtos/zephyr-build:latest \
  /workdir/build/zephyr/zephyr.exe
```

You should see output like:

```
OTP Generator (TOTP)
Secret (Base32, no padding): <base32>
TOTP 123456 (valid 30s)
```

## Notes
- This sample uses mbedTLS for HMAC‑SHA1 (configured in `prj.conf`).
- If you specifically require the legacy `native_posix_64`, use an older Zephyr release where that board exists. Otherwise, use `native_sim/native/64` as shown above.

