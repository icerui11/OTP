.. zephyr:code-sample:: minimal_trng
   :name: Minimal TRNG

   Print a hello banner and 16 bytes from the SoC TRNG.

Overview
********

This sample is based on the hello_world application and additionally reads
cryptographically secure random bytes from the platform entropy source
(typically a hardware TRNG) using :c:func:`sys_csrand_get`.

It targets TI SimpleLink CC26x2/CC2652 platforms (e.g. ``cc26x2r1_launchxl``)
where the TRNG is enabled in the device tree. It will also work on any board
that provides a Zephyr entropy driver.

Building and Running
********************

Example for the CC26x2R1 LaunchXL:

.. zephyr-app-commands::
   :zephyr-app: samples/basic/minimal-trng
   :board: cc26x2r1_launchxl
   :goals: build flash
   :compact:

Sample Output
=============

.. code-block:: console

   Minimal TRNG sample on cc26x2r1_launchxl
   TRNG (16 bytes): 7A 11 5C 02 8E 61 34 9B B1 0C 5D E0 6A 27 49 3F

