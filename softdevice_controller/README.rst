.. _softdevice_controller:

SoftDevice Controller
#####################

The |controller| is an RTOS-agnostic library built for the Nordic Semiconductor devices that support Bluetooth.
The library utilizes services provided by the :ref:`mpsl`.

The |controller| is distributed in different variants containing different features.
The libraries are available as soft-float, softfp-float, and hard-float builds for the nRF52, nRF54H, nRF54L, and nRF71 Series, and as a soft-float build for the nRF53 Series.

.. include:: ../doc/nrf52_series_ncs_note.rst

|BLE| feature support:

+--------------------------------+-----------------+--------------+-----------+
|                                | Peripheral-only | Central-only | Multirole |
+================================+=================+==============+===========+
| 2 Mbps PHY                     | X               | X            | X         |
+--------------------------------+-----------------+--------------+-----------+
| Advertiser                     | X               |              | X         |
+--------------------------------+-----------------+--------------+-----------+
| Peripheral                     | X               |              | X         |
+--------------------------------+-----------------+--------------+-----------+
| Scanner                        |                 | X            | X         |
+--------------------------------+-----------------+--------------+-----------+
| Central                        |                 | X            | X         |
+--------------------------------+-----------------+--------------+-----------+
| Data Length Extensions         | X               | X            | X         |
+--------------------------------+-----------------+--------------+-----------+
| Advertising Extensions         |                 |              | X         |
+--------------------------------+-----------------+--------------+-----------+
| Periodic Advertising           |                 |              | X         |
+--------------------------------+-----------------+--------------+-----------+
| Connectionless CTE Advertising |                 |              | X         |
+--------------------------------+-----------------+--------------+-----------+
| Connection CTE Response        |                 |              | X         |
+--------------------------------+-----------------+--------------+-----------+
| Coded PHY (Long Range)         |                 |              | X         |
+--------------------------------+-----------------+--------------+-----------+
| LE Power Control Request       | X               | X            | X         |
+--------------------------------+-----------------+--------------+-----------+
| LE Path Loss Monitoring        | X               | X            | X         |
+--------------------------------+-----------------+--------------+-----------+
| Periodic Advertising Sync      |                 |              | X         |
| Transfer - Sender              |                 |              |           |
+--------------------------------+-----------------+--------------+-----------+
| Periodic Advertising Sync      |                 |              | X         |
| Transfer - Receiver            |                 |              |           |
+--------------------------------+-----------------+--------------+-----------+
| Sleep Clock Accuracy Updates   |                 |              | X         |
+--------------------------------+-----------------+--------------+-----------+
| Periodic Advertising with      |                 |              | X         |
| Responses - Advertiser         |                 |              |           |
+--------------------------------+-----------------+--------------+-----------+
| Periodic Advertising with      |                 |              | X         |
| Responses - Scanner            |                 |              |           |
+--------------------------------+-----------------+--------------+-----------+
| Connected Isochronous Stream   |                 |              | X         |
| - Central                      |                 |              |           |
+--------------------------------+-----------------+--------------+-----------+
| Connected Isochronous Stream   |                 |              | X         |
| - Peripheral                   |                 |              |           |
+--------------------------------+-----------------+--------------+-----------+
| Isochronous Broadcaster        |                 |              | X         |
+--------------------------------+-----------------+--------------+-----------+
| Synchronized Receiver          |                 |              | X         |
+--------------------------------+-----------------+--------------+-----------+
| Connection Subrating           |                 |              | X         |
+--------------------------------+-----------------+--------------+-----------+
| Channel Sounding               |                 |              | X         |
+--------------------------------+-----------------+--------------+-----------+
| LL Extended Feature Set        |                 |              | X         |
+--------------------------------+-----------------+--------------+-----------+
| Frame Space Update             |                 |              | X         |
+--------------------------------+-----------------+--------------+-----------+
| Shorter Connection Intervals   |                 |              | X         |
+--------------------------------+-----------------+--------------+-----------+
| LE Flushable ACL Data          |                 |              | X         |
+--------------------------------+-----------------+--------------+-----------+
| Channel Classification         |                 |              | X         |
+--------------------------------+-----------------+--------------+-----------+
| Decision Based Advertising     |                 |              | X         |
| Filtering                      |                 |              |           |
+--------------------------------+-----------------+--------------+-----------+
| Unified Test Protocol          |                 |              | X         |
+--------------------------------+-----------------+--------------+-----------+

.. note::
   The following limitations apply to the listed features:

   * For Connectionless CTE Advertising, angle of arrival (AoA) is supported, but angle of departure (AoD) is not.
   * For Connection CTE Response, angle of arrival (AoA) is supported, but angle of departure (AoD) is not.
   * For Periodic Advertising Sync Transfer - Receiver, only one sync transfer reception may be in progress at any one time per link.
   * For the Channel Classification feature, the support is experimental.
   * For the Decision Based Advertising Filtering feature, the support is experimental.
   * For the Isochronous Channels features, nRF52820 and nRF52833 are the nRF52 Series devices that support encrypting and decrypting the Isochronous Channels packets.
   * For the nRF54L and nRF71 Series devices, the SoftDevice Controller in non-secure mode is experimental.
   * Channel Sounding is not supported on the nRF52 and nRF53 Series devices.
   * For the Unified Test Protocol feature, the support is experimental.
   * For the Shorter Connection Intervals feature:

     * The minimum connection interval can be achieved using the lowest supported ACL frame space, 2 Mbps PHY, and 27-byte data length.
     * The minimum supported connection intervals for each device family are as follows:

       * nRF52 Series: 750 μs
       * nRF53 Series: 750 μs
       * nRF54L Series: 625 μs
       * nRF54H Series: 750 μs
       * nRF71 Series: 625 μs

     * If the minimum connection event length mode is enabled using :c:func:`sdc_hci_cmd_vs_min_conn_event_length_mode_enable`, the minimum supported connection intervals are as follows:

       * nRF52 Series: 625 μs
       * nRF53 Series: 625 μs
       * nRF54L Series: 500 μs
       * nRF54H Series: 625 μs
       * nRF71 Series: 500 μs

.. _sdc_proprietary_feature_support:

Proprietary feature support:

+--------------------------+-----------------+--------------+-----------+-----------------------------------------------------------------------------+
|                          | Peripheral-only | Central-only | Multirole | Description                                                                 |
+==========================+=================+==============+===========+=============================================================================+
| Low Latency Packet mode  |                 |              | X         | Enables using connection intervals below 7.5 ms                             |
+--------------------------+-----------------+--------------+-----------+-----------------------------------------------------------------------------+
| QoS Conn Event Reports   | X               | X            | X         | Reports QoS for every connection event.                                     |
|                          |                 |              |           | The application can then set an adapted channel map to avoid busy channels. |
+--------------------------+-----------------+--------------+-----------+-----------------------------------------------------------------------------+
| QoS Channel Survey       |                 | X            | X         | Provides measurements of the energy levels on the Bluetooth LE channels.    |
|                          |                 |              |           | The application can then set an adapted channel map to avoid busy channels. |
+--------------------------+-----------------+--------------+-----------+-----------------------------------------------------------------------------+
| Advertising Report       |                 | X            | X         | Appends the RF channel index after ``RSSI`` in LE Advertising Report        |
| channel index            |                 |              |           | events, and after ``Data`` in LE Extended Advertising Report events for     |
|                          |                 |              |           | legacy advertising PDUs.                                                    |
+--------------------------+-----------------+--------------+-----------+-----------------------------------------------------------------------------+


.. note::

   Low Latency Packet mode is not supported on the nRF53 Series.

.. toctree::
   :maxdepth: 2
   :caption: Subpages:

   doc/softdevice_controller
   doc/scheduling
   doc/isochronous_channels
   doc/channel_sounding
   doc/rfphy_test
   limitations
   CHANGELOG
   doc/api
