RTT test app
############

Exercises RTT terminals such as `scat <https://github.com/golovinengineer/scat>`_.

- Up/down channel 0: the Zephyr shell, with log output and a ``heartbeat N`` log every second.
- Up channel 1 (``Ticks``): ``tick N`` every 100 ms, so lost data shows as a gap.
- The same shell on the board's serial port (VCOM on Nordic DKs).
- ``kernel reboot cold`` in the shell resets the target.

Build and flash for the nRF54L15 DK:

.. code-block:: console

   west build -b nrf54l15dk/nrf54l15/cpuapp app_rtt
   west flash
