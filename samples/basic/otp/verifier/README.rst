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
