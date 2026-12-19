^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
Changelog for lib-kangaroo-x2-cpp
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

Unreleased
----------

Fixes
~~~~~
* Serial errors (e.g. USB adapter unplugged) no longer terminate the host
  process: every LibSerial exception is caught and reported as a failed
  read, write or open.
* A port can be reopened after it has been closed: the exclusive mode set by
  LibSerial is cleared before closing.
* Timeouts use a monotonic clock and are no longer affected by system clock
  changes (NTP corrections, manual date changes).
* ``KangarooTimeout`` takes a signed value, so ``KANGAROO_INFINITE_TIMEOUT``
  is handled without relying on an implementation-defined conversion.
* ``calculateDiffDriveUnits()`` returns ``false`` for invalid geometry (zero
  or negative values) instead of dividing by zero.

Changes
~~~~~~~
* ``Stream::writeBuffer()`` returns the number of bytes written, or ``-1`` on
  error.
* ``Stream::readByte()`` no longer prints a message for every read timeout,
  which is a normal condition while waiting for a reply.
* ``Stream::openSerialPort()`` takes a ``const std::string &`` and defaults to
  115200 baud, the highest rate supported by the Kangaroo x2.

Initial version (2024-03-10)
----------------------------
* Port of the Dimension Engineering "Arduino Library for Kangaroo Packet
  Serial" v1.0.6 to Linux, using LibSerial for the serial communication.
* All the code in the ``kx2`` namespace.
* ``calculateDiffDriveUnits()`` helper to compute the drive and turn units of
  a differential drive robot.
* Examples for mixed mode control and tuning.
