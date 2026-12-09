.. _scan_limitations:

sCAN limitations
################

When working with sCAN, you should be aware of the following limitations.

.. contents::
   :local:
   :depth: 2

v0.2.0
******

Refer to the following detailed descriptions of current limitations:

* The sCAN time segment parameters in :c:struct:`nrf_scan_timing_t` (``prop_seg``, ``phase_seg1``, and ``phase_seg2``) must comply with CAN Specification 2.0 A/B.
* The ``prescaler`` parameter in :c:struct:`nrf_scan_timing_t` has a minimum value of ``8``.
* The baud rate calculation assumes that the SoC runs at its highest base clock frequency (see :ref:`scan_timing`).
* At the protocol level, sCAN can receive overload frames but cannot transmit them.
* sCAN supports classic CAN only, with at most 8 data bytes per frame.
  CAN FD is not supported.
* In ``ONESHOT`` mode, sCAN always raises ``NRF_SCAN_EVT_TX_COMPLETE`` after one transmission attempt.
* On ``NRF_SCAN_EVT_TX_COMPLETE`` in ``ONESHOT`` mode, call :c:func:`nrf_scan_get_status`.
  ``NRF_SCAN_ERROR_ARBITRATION_LOST`` means another node won arbitration.
* If the winning frame matches an RX filter, ``NRF_SCAN_EVT_RX_COMPLETE`` follows, usually in the same interrupt.
  Resend the frame if your transmission did not succeed.
* In ``NRF_SCAN_STATE_BUS_OFF``, sCAN does not drive the bus, receive frames, or report errors.
* sCAN leaves bus-off after 128 sequences of 11 recessive bits and returns to ``NRF_SCAN_STATE_ERROR_ACTIVE``.
* While bus-off, :c:func:`nrf_scan_send` is rejected.
  A transmission started through DPPI is dropped without an event.
* ``NRF_SCAN_EVT_TX_COMPLETE`` is raised only for the transmission that was pending when bus-off started.
* When several error conditions are set at once, :c:func:`nrf_scan_get_status` returns ``NRF_SCAN_ERROR_PROTOCOL`` instead of a specific code.
* Only one transmission can be pending.
  :c:func:`nrf_scan_send` returns ``NRF_SCAN_ERROR_BUSY`` until it completes.
  There is no transmit queue.
* sCAN supports up to 4 RX mailboxes and filters.
* A mailbox stays locked after a filter match until the application calls :c:func:`nrf_scan_unlock_rx_mailbox`.
  New matches for that mailbox are not stored until it is unlocked.
* :c:func:`nrf_scan_abort` and :c:func:`nrf_scan_disable` set sCAN to ``NRF_SCAN_STATE_STOPPED``, reset the error counters, and clear the timing configuration.
  Call :c:func:`nrf_scan_timing` again before the next :c:func:`nrf_scan_send`.
* Only one sCAN instance is supported.
  API functions are not reentrant for the same instance, except when called from the event handler.
* DPPI subscriptions are disabled by default.
* DPPI role map and subscription settings from :c:func:`nrf_scan_dppi_role_map_set` and :c:func:`nrf_scan_dppi_subscribe_enable` are cleared by :c:func:`nrf_scan_uninit` followed by :c:func:`nrf_scan_init`.
  They cannot be changed while a request is in flight.

v0.1.0
******

Refer to the following detailed descriptions of current limitations:

* The sCAN time segment parameters in :c:struct:`nrf_scan_timing_t` (``prop_seg``, ``phase_seg1``, and ``phase_seg2``) must comply with CAN Specification 2.0 A/B.
* The ``prescaler`` parameter in :c:struct:`nrf_scan_timing_t` has a minimum value of ``8``.
* sCAN fault confinement has not been fully verified.
* At the protocol level, sCAN can receive overload frames but cannot transmit them.
