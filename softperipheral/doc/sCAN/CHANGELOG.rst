.. _scan_changelog:

sCAN changelog
###############

.. contents::
   :local:
   :depth: 2

All the notable changes to sCAN are documented on this page.
Refer to :ref:`intro_soft_peripherals_platform_support` for supported Nordic devices for each version.

v0.2.0
******

See the list of changes for the current release.

* Added:

  * The ``NRF_SCAN_ERROR_ARBITRATION_LOST`` error code from :c:func:`nrf_scan_get_status` when another node wins arbitration.

* Updated:

  * Fault confinement is now fully verified, including ``NRF_SCAN_STATE_ERROR_WARNING``, ``NRF_SCAN_STATE_ERROR_PASSIVE``, and ``NRF_SCAN_STATE_BUS_OFF``, and recovery from bus-off.
  * Limitations and behavioral documentation. See :ref:`scan_limitations`.

* Fixed:

  * Arbitration loss is no longer reported as ``NRF_SCAN_ERROR_PROTOCOL``.
  * Missed sCAN events when the VPR event flag was cleared before the IRQ handler read it.

v0.1.0
******

This is an initial release.

* Added support for the following features on nRF54L Series devices:

  * Standard and extended message formats.
  * API-based transmission and reception of data and remote frames.
  * Protocol-level transmission and reception of error frames, and reception of overload frames.
  * Error detection and signaling.
  * Fault confinement.
  * Mailbox system.
  * Message filtering using an ID and mask with a configurable bit width.
