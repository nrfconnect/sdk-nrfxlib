.. _mpsl:

Multiprotocol Service Layer
===========================

The Multiprotocol Service Layer (MPSL) is a set of libraries that provide common services for single and multiprotocol implementations.

The libraries are available as soft-float, softfp-float, and hard-float builds for the nRF52, nRF54H, nRF54L, and nRF71 Series, and as a soft-float build for the nRF53 Series.

.. include:: ../doc/nrf52_series_ncs_note.rst

These libraries provide the following key features:

* Timeslot.
  It allows the application to schedule its own events concurrently with other protocols.
* Radio notifications.
  It provides a configurable interrupt, usable before and/or after radio activity.
* TX Power control.
  It provides an API for setting the maximum TX power per channel.
* Clock control.
  It provides an API for configuring and controlling the low and high-frequency clock.
* FEM.
  It provides an API for controlling external Front-End Modules.
* SoC Temperature.
  It provides an API for obtaining the temperature measured on the SoC.
* Short-Range External Radio Coexistence.
  It provides an API that allows the application to interface with several types of packet traffic arbiters (PTAs).

To enable MPSL in |NCS| applications, use the :kconfig:option:`CONFIG_MPSL` Kconfig option.

.. toctree::
   :maxdepth: 2
   :caption: Subpages:

   doc/mpsl
   doc/clock
   doc/timeslot
   doc/radio_notification
   doc/tx_power_control
   doc/fem
   doc/cx
   doc/pm
   CHANGELOG
   doc/api
