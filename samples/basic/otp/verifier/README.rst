.. _otp_verifier:

OTP Verifier (TOTP)
===================

This sample decodes a configured Base32 secret and prints/verifies the current
6-digit TOTP code every second with a ±1 step validation window.

Override the secret at build time:

.. code-block:: bash

   west build -b native_posix samples/basic/otp/verifier -- -DOVERLAY_CONFIG=prj.conf -Dcpp.extra_defs=OTP_BASE32_SECRET=\"YOURBASE32\"

Examples:

.. code-block:: bash

   west build -b native_posix samples/basic/otp/verifier
   west build -b cc2652r1_launchxl samples/basic/otp/verifier

Build and run with Docker (native 64-bit)
----------------------------------------

Use Zephyr's official build image and the modern native simulator
(`native_sim/native/64`). Run these from your Zephyr workspace root (the
directory that contains both ``zephyr/`` and ``modules/``). They inject a
Base32 secret at configure time so the verifier checks the same TOTP code as
your generator.

1) Pull the build image

.. code-block:: bash

   docker pull ghcr.io/zephyrproject-rtos/zephyr-build:latest

2) Build the verifier with your Base32 secret

Pick a Base32 string (no padding). Example: ``JBSWY3DPEHPK3PXP``.

.. code-block:: bash

   SECRET_BASE32=JBSWY3DPEHPK3PXP
   docker run --rm \
     -e SECRET_BASE32="$SECRET_BASE32" \
     -v "$PWD":/work \
     ghcr.io/zephyrproject-rtos/zephyr-build:latest \
     bash -lc '
       set -e
       export ZEPHYR_BASE=/work/zephyr
       cmake -S /work/zephyr/samples/basic/otp/verifier -B /work/build-otp-verifier -DBOARD=native_sim/native/64 -Dcpp.extra_defs=OTP_BASE32_SECRET=\"$SECRET_BASE32\"
       cmake --build /work/build-otp-verifier -v
     '

3) Run the binary

.. code-block:: bash

   docker run --rm \
     -v "$PWD":/work \
     ghcr.io/zephyrproject-rtos/zephyr-build:latest \
     /work/build-otp-verifier/zephyr/zephyr.exe

When using the same Base32 secret as the generator, the verifier prints lines like:

::

   OTP Verifier (TOTP)
   Base32 Secret: JBSWY3DPEHPK3PXP
   Code 123456 -> ACCEPT (valid 30s)

Notes
-----
- If your Zephyr setup uses ``native_posix``/``native_posix_64``, adjust
  ``-DBOARD=...`` accordingly.
- The container uses the host clock, so the code window stays aligned with
  the generator.
