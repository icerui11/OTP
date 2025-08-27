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
