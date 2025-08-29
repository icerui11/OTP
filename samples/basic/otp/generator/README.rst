.. _otp_generator:

OTP Generator (TOTP)
====================

This sample generates a random Base32 TOTP secret using ``sys_csrand_get`` and prints
rolling 6-digit TOTP codes every second (30-second step). The Base32 string omits
padding for convenience.

Supported targets include native_posix and TI CC2652 LaunchPad.

Build and run (native_posix):

.. code-block:: bash

   west build -b native_posix samples/basic/otp/generator -t run

Build (TI CC2652 LaunchPad example):

.. code-block:: bash

   west build -b cc2652r1_launchxl samples/basic/otp/generator

Build and run with Docker (native 64-bit)
----------------------------------------

Use Zephyr's official build image and the modern native simulator
(`native_sim/native/64`). Run these from your Zephyr workspace root (the
directory that contains both ``zephyr/`` and ``modules/``) so mbedTLS and other
modules are available. Build artifacts go to a separate directory.

1) Pull the build image

.. code-block:: bash

   docker pull ghcr.io/zephyrproject-rtos/zephyr-build:latest

2) Build the sample for 64-bit native simulator

.. code-block:: bash

   docker run --rm \
     -v "$PWD":/work \
     ghcr.io/zephyrproject-rtos/zephyr-build:latest \
     bash -lc '
       set -e
       export ZEPHYR_BASE=/work/zephyr
       cmake -S /work/zephyr/samples/basic/otp/generator -B /work/build-otp-generator -DBOARD=native_sim/native/64
       cmake --build /work/build-otp-generator -v
     '

docker run --rm -it -v `pwd`:/workdir ghcr.io/zephyrproject-rtos/zephyr-build sh -c "cd /workdir/zephyr && west build -p -b native_sim/native/64 /workdir/zephyr/samples/basic/otp/generator | cat"

3) Run the binary

.. code-block:: bash

   docker run --rm \
     -v "$PWD":/work \
     ghcr.io/zephyrproject-rtos/zephyr-build:latest \
     /work/zephyr/build/zephyr/zephyr.exe

Tip: If you are currently in ``zephyr/`` instead of the workspace root, run the
Docker commands from the workspace root (one level up), or replace the mount
with ``-v "$(dirname "$PWD")":/work`` and keep ``ZEPHYR_BASE=/work/zephyr``.

You should see output similar to:

::

   OTP Generator (TOTP)
   Secret (Base32, no padding): <base32>
   TOTP 123456 (valid 30s)

Notes
-----
- If your environment still uses the legacy ``native_posix_64``, select an
  older Zephyr release where that board exists; otherwise prefer
  ``native_sim/native/64``.
- The container uses the host clock, so TOTP timing aligns with other local
  processes.

Optional: use a fixed Base32 secret
-----------------------------------

You can build the generator with a constant Base32 secret (no padding) by
defining ``OTP_BASE32_SECRET`` at configure time. This makes it easy to match
the verifier.

.. code-block:: bash

   SECRET_BASE32=JBSWY3DPEHPK3PXP
   docker run --rm \
     -e SECRET_BASE32="$SECRET_BASE32" \
     -v "$PWD":/work \
     ghcr.io/zephyrproject-rtos/zephyr-build:latest \
     bash -lc '
       set -e
       export ZEPHYR_BASE=/work/zephyr
       cmake -S /work/zephyr/samples/basic/otp/generator -B /work/build-otp-generator -DBOARD=native_sim/native/64 -Dcpp.extra_defs=OTP_BASE32_SECRET=\"$SECRET_BASE32\"
       cmake --build /work/build-otp-generator -v
     '

When ``OTP_BASE32_SECRET`` is set, the app decodes and uses it; otherwise it
generates a new random secret and prints it.
