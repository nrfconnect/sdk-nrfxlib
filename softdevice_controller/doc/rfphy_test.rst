.. _softdevice_controller_rfphy_test:

RFPHY testing
#############

.. contents::
   :local:
   :depth: 2

The |controller| includes several test tools that let you verify the radio (RFPHY) of a device, for example during conformance, certification, and production testing.
All of them run on the implementation under test (IUT) and are controlled by an external tester or tool.

This page gives an overview of the available tools, how to enable and how to use them.

Overview
********

The following test tools are available:

.. list-table::
   :header-rows: 1
   :widths: 15 35 30 20

   * - Tool
     - Purpose
     - Transport
     - Sample code
   * - Direct Test Mode (DTM)
     - Transmitter and receiver tests as defined in the `Bluetooth Core Specification`_, Vol 6, Part F.
       Can be used for Bluetooth RFPHY conformance with external test tools.
     - HCI (LE Test commands), or 2-wire UART.
     - :ref:`nrf:direct_test_mode`
   * - Unified Test Protocol (UTP)
     - Generic, message-based test protocol as defined in the `Bluetooth Core Specification`_, Vol 6, Part F, Section 5.
       Can be used for Bluetooth RFPHY conformance with external test tools.
     - HCI or Over The Air (OTA), see the `Bluetooth Core Specification`_, Vol 6, Part F, Section 5 and Vol 6, Part B, Section 2.4.2.56.
     - :ref:`nrf:bluetooth_utp`
   * - UTP Vendor Specific (UTP VS)
     - Nordic-specific extension of UTP.
       Expands UTP with more test parameters and reports.
       Can be used for regulatory testing.
     - HCI or Over The Air (OTA).
     - :ref:`nrf:bluetooth_utp`


Choosing a tool
===============

* Use DTM when you need a specification-defined interface that works with any standard tester, or when the 2-wire UART interface is required.
* Use UTP when you need a specification-defined interface that works with standard testers with UTP support and where additional configurability or OTA testing is required.
* Use UTP VS when you need Nordic-specific test features that are not available in the `Bluetooth Core Specification`_.

Enabling the tools
******************

When building an |NCS| application, the tools can be enabled through Kconfig options.
The following table gives a high-level summary.
Details for each tool follow in later sections.

.. list-table::
   :header-rows: 1
   :widths: 30 70

   * - Tool
     - Main Kconfig options
   * - DTM
     - :kconfig:option:`CONFIG_BT_CTLR_DTM_HCI` enables DTM over HCI.
   * - UTP
     - :kconfig:option:`CONFIG_BT_CTLR_SDC_UTP_HCI` enables UTP over HCI and selects :kconfig:option:`CONFIG_BT_CTLR_DTM_HCI`.
       :kconfig:option:`CONFIG_BT_CTLR_SDC_UTP_HCI_BUFFER_SIZE` sets the size of the UTP over HCI buffers.
       :kconfig:option:`CONFIG_BT_CTLR_SDC_UTP_OTA` enables the Over The Air transport and selects :kconfig:option:`CONFIG_BT_CTLR_DTM_HCI`.
       :kconfig:option:`CONFIG_BT_CTLR_SDC_UTP_OTA_BUFFER_SIZE` sets the size of the UTP OTA buffers.
   * - UTP VS
     - :kconfig:option:`CONFIG_BT_CTLR_SDC_UTP_VS_NORDIC` enables UTP VS and depends on :kconfig:option:`CONFIG_BT_CTLR_SDC_UTP_HCI` or :kconfig:option:`CONFIG_BT_CTLR_SDC_UTP_OTA`.

Source-level API
================

Applications built without |NCS| cannot use the Kconfig options mentioned above, and must call the corresponding ``sdc_support_*`` functions before :c:func:`sdc_enable` to enable the tools:

* :c:func:`sdc_support_direct_test_mode` for DTM.
* :c:func:`sdc_support_utp_hci` for UTP over HCI.
* :c:func:`sdc_support_utp_ota_central` and :c:func:`sdc_support_utp_ota_peripheral` for UTP OTA, depending on which roles must support it.
* :c:func:`sdc_support_utp_vs` to enable the Nordic vendor-specific UTP additions.

The memory required for UTP is configured with :c:enumerator:`SDC_CFG_TYPE_UTP_CFG`.

Controller integration and concurrent use
*****************************************

All test tools integrate with the |controller|.
Test packets are scheduled with the highest priority and starve :ref:`MPSL timeslots <mpsl_timeslot>` and Bluetooth roles like advertiser, scanner and connections.
If UTP with the OTA transport is being used, the test packets are interleaved with the governing ACL connection.

.. _softdevice_controller_dtm:

Direct Test Mode
****************

Direct Test Mode (DTM) is a test mode defined in the `Bluetooth Core Specification`_, Vol 6, Part F.
It lets a tester put the radio of the IUT in a continuous transmit or receive state, without a Bluetooth LE connection, and measure the radio performance.
DTM can be used for RFPHY conformance testing, and for production and development tests of the radio.

The tester controls the IUT.
The IUT is not required to know the identity of the tester, and no pairing, advertising, or connection is involved.

Supported commands
==================

The following HCI commands are used for DTM, as defined in the `Bluetooth Core Specification`_, Vol 4, Part E:

* HCI LE Receiver, Section 7.8.28.
* HCI LE Transmitter Test, Section 7.8.29.
* HCI LE Test End, Section 7.8.30.

Test setup
==========

The `Bluetooth Core Specification`_ defines two ways of controlling the IUT:

* HCI: The tester sends the LE Test commands (HCI LE Transmitter Test, HCI LE Receiver Test, and HCI LE Test End) to the controller through the HCI transport.
  The commands are defined in the `Bluetooth Core Specification`_, Vol 4, Part E, Section 7.8.28, Section 7.8.29, and Section 7.8.30.
  This is the interface that the |controller| supports through the :kconfig:option:`CONFIG_BT_CTLR_DTM_HCI` Kconfig option.
* 2-wire UART: The tester sends the DTM commands directly to the IUT over a dedicated UART interface.
  The interface is defined in the `Bluetooth Core Specification`_, Vol 6, Part F.
  The application translates the commands to the corresponding LE Test commands of the |controller|.
  See the :ref:`nrf:direct_test_mode` sample for an implementation.

With the HCI interface, the tester interacts directly with the |controller|:

.. figure:: pic/rfphy_test/hci_interface.svg
   :alt: Tester connected to the IUT over HCI
   :align: center
   :width: 40%

   HCI interface

With the 2-wire UART interface, the tester interacts with a host application on the IUT, which in turn controls the |controller|:

.. figure:: pic/rfphy_test/uart_interface.svg
   :alt: Tester connected to a host application on the IUT over a 2-wire UART
   :align: center
   :width: 60%

   2-wire UART interface

Test procedure
==============

A test consists of the following steps:

1. The tester starts a transmitter or receiver test, and sets the parameters of the test:

   * The RF channel, from 0 to 78, which gives the frequency ``2402 + channel`` MHz.
   * The PHY, like LE 1M, LE 2M, or LE Coded (S=8 or S=2).
   * For the transmitter test, the payload pattern and the length of the test packets.

   There are multiple versions of the test commands, which add more parameters to for example set the transmit power.
#. The IUT transmits test packets continuously, or receives test packets and counts them.
#. The tester ends the test with the LE Test End command.
   For the receiver test, the IUT then reports the number of correctly received packets.
   The tester can use this information to calculate the packet error rate and the receiver sensitivity.

The tester also analyzes the output of the IUT.
For an IUT transmitter test, the tester measures the transmitted signal, for example output power, frequency offset, and modulation characteristics.
For an IUT receiver test, the tester transmits test packets with a known power and pattern.

The following message sequence chart shows a DTM receiver test over HCI:

.. msc::
    hscale = "2";
    Tester, IUT;
    |||;
    Tester=>IUT  [label = "HCI LE Receiver Test (channel, PHY, modulation index)"];
    Tester<<IUT  [label = "HCI Command Complete"];
    ...  [label = "The tester transmits test packets"];
    |||;
    Tester=>IUT  [label = "HCI LE Test End"];
    Tester<<IUT  [label = "HCI Command Complete (number of received packets)"];
    |||;

A transmitter test follows the same sequence.
The tester starts with HCI LE Transmitter Test, and the IUT transmits the test packets until the tester sends HCI LE Test End.

Further reading
===============

* The Direct Test Mode, Test Setup, and HCI test command descriptions are in the `Bluetooth Core Specification`_:

  * Vol 6, Part F: Direct Test Mode, including the 2-wire UART interface and the test packet definitions.
  * Vol 4, Part E, Section 7.8.28: LE Receiver Test command.
  * Vol 4, Part E, Section 7.8.29: LE Transmitter Test command.
  * Vol 4, Part E, Section 7.8.30: LE Test End command.

* The test procedures and the test cases that use DTM or UTP are described alongside the `Bluetooth Core Specification`_.
* The :ref:`nrf:direct_test_mode` sample describes DTM testing with test equipment, another development kit, or the Direct Test Mode app.

.. _softdevice_controller_utp:

Unified Test Protocol
*********************

The Unified Test Protocol (UTP) is a test protocol defined in the `Bluetooth Core Specification`_, Vol 6, Part F, Section 5.
It replaces the DTM commands with a set of configuration, control, and report messages.
The messages are encoded as type-length-value (TLV) triplets, as described in Vol 6, Part F, Section 5.2.
Multiple TLVs can be concatenated when sending them over the underlying transport protocol.
The tester can configure the tests with more parameters than DTM provides, for example the payload and the packet count.
The tester can also query the features that the IUT supports and receive reports from the IUT, such as the receiver quality counters.

Messages
========

The UTP messages are grouped by their purpose:

.. list-table::
   :header-rows: 1
   :widths: 25 20 55

   * - Message group
     - Specification
     - Description
   * - Configuration
     - Vol 6, Part F, Section 5.3
     - Sent by the tester to set the test and radio parameters.
   * - Tester to IUT control
     - Vol 6, Part F, Section 5.4
     - Sent by the tester to start or stop the test, or to reset the configuration to the default values.
   * - IUT to tester control
     - Vol 6, Part F, Section 5.5
     - Sent by the IUT, for example to accept or reject a message from the tester.
   * - Report
     - Vol 6, Part F, Section 5.6
     - Sent by the IUT to report supported features or the results of a test.

The configuration, control, and report messages also include vendor-specific messages, which are used by :ref:`UTP Vendor Specific <softdevice_controller_utp_vs>`.

Test procedure
==============

A UTP test consists of the following steps:

1. The tester optionally sends ``UTP_Query_Supported_Features``, and the IUT reports with ``UTP_Report_Supported_Features``.
#. The tester sends the configuration messages.
   The IUT answers each message with ``UTP_Accept``, or with ``UTP_Reject`` if it does not support the message or the parameter value.
   The parameters that are not configured keep their default values, which are defined in Table 5.2 in the `Bluetooth Core Specification`_, Vol 6, Part F.
#. The tester sends ``UTP_Start_Test``.
   The IUT starts to transmit or receive.
#. The IUT sends ``UTP_Test_Ended`` when it has sent the configured number of packets.
#. The tester ends the test by sending ``UTP_Stop_Test``.
   This is also required when the IUT has already sent ``UTP_Test_Ended``.
   The IUT then answers with an acknowledgment or, for a receiver test, with the requested reports.
#. The tester can send ``UTP_Reset`` to restore the default values for all configuration.
   The IUT answers with ``UTP_Reset_Accept``.

The following message sequence chart shows a UTP receiver test:

.. msc::
    hscale = "2";
    Tester, IUT;
    |||;
    Tester=>IUT  [label = "UTP_Query_Supported_Features"];
    Tester<<IUT  [label = "UTP_Report_Supported_Features"];
    Tester=>IUT  [label = "UTP_Reset"];
    Tester<<IUT  [label = "UTP_Reset_Accept"];
    Tester=>IUT  [label = "UTP_Set_RF_Channel"];
    Tester<<IUT  [label = "UTP_Accept"];
    Tester=>IUT  [label = "UTP_Set_Packet_Payload, UTP_Set_PHY, ..."];
    Tester<<IUT  [label = "UTP_Accept (one for each message)"];
    Tester=>IUT  [label = "UTP_Start_Test"];
    Tester<<IUT  [label = "UTP_Accept"];
    ...  [label = "The tester transmits test packets"];
    |||;
    Tester=>IUT  [label = "UTP_Stop_Test (Send_Report = 0x01)"];
    Tester<<IUT  [label = "UTP_Report_Receiver_Quality_Counters"];
    |||;

For a transmitter test, the IUT transmits the test packets and answers ``UTP_Stop_Test`` with ``UTP_Accept``.
If a transmitter test configures the number of packets to transmit, the IUT sends the ``UTP_Test_Ended`` message once it transmitted all packets.

Transports
==========

The UTP messages can be sent over two transports.

HCI
---

The tester sends each UTP message to the IUT with the HCI LE UTP Send command, and the IUT returns the responses and reports with the HCI LE UTP Receive event.
These are defined in the `Bluetooth Core Specification`_, Vol 4, Part E, Section 7.8.153 (LE UTP Send command) and Section 7.7.65.49 (LE UTP Receive event).

The HCI transport is enabled by setting :kconfig:option:`CONFIG_BT_CTLR_SDC_UTP_HCI`.
The :ref:`nrf:bluetooth_utp` sample shows how to use the HCI transport.

.. figure:: pic/rfphy_test/utp_hci.svg
   :alt: UTP over HCI with an upper and a lower tester
   :align: center
   :width: 70%

   UTP over HCI

Over The Air
------------

The OTA transport lets a tester control an IUT that is connected to another device through a Bluetooth LE connection.
This enables the IUT to be configured and tested without a wired setup.
The UTP messages are sent in the ``LL_OTA_UTP_IND`` link layer control PDU, which is defined in the `Bluetooth Core Specification`_, Vol 6, Part B, Section 2.4.2.56.

The OTA transport is enabled with :kconfig:option:`CONFIG_BT_CTLR_SDC_UTP_OTA`.

.. figure:: pic/rfphy_test/utp_ota.svg
   :alt: UTP over the air with an upper and a lower tester
   :align: center
   :width: 70%

   UTP over the air

When the OTA transport is used, the test packets are interleaved with the ACL connection events.
The test packets are sent at a regular interval from the end of the exclusion period, counting from the start of the ACL connection event, until the guard time before the next ACL connection event.
The guard time is the larger of 625 µs and the sum of the inter-frame space (T_IFS) and the window widening (WW).

.. figure:: pic/rfphy_test/ota_timing.svg
   :alt: Timing of UTP test packets between ACL connection events
   :align: center
   :width: 100%

   Test packets between ACL connection events

The |controller| has a single UTP configuration set.
UTP OTA is only supported on a single ACL connection.
If the IUT has multiple ACL connections, UTP messages are only accepted on the first established link.

Kconfig options
===============

The following Kconfig options configure UTP:

* :kconfig:option:`CONFIG_BT_CTLR_SDC_UTP_HCI` enables UTP over HCI.
* :kconfig:option:`CONFIG_BT_CTLR_SDC_UTP_HCI_BUFFER_SIZE` sets the size, in octets, of each of the two UTP over HCI buffers (RX and TX).
* :kconfig:option:`CONFIG_BT_CTLR_SDC_UTP_OTA` enables the OTA transport.
* :kconfig:option:`CONFIG_BT_CTLR_SDC_UTP_OTA_BUFFER_SIZE` sets the size, in octets, of each of the two UTP OTA buffers (RX and TX).

Further reading
===============

* The UTP messages and the TLV format are described in the `Bluetooth Core Specification`_, Vol 6, Part F, Section 5:

  * Section 5.2: TLV format.
  * Section 5.3: Configuration messages.
  * Section 5.4: Control messages.
  * Section 5.5: IUT to tester control messages.
  * Section 5.6: Report messages.

* The ``LL_OTA_UTP_IND`` PDU is described in the `Bluetooth Core Specification`_, Vol 6, Part B, Section 2.4.2.56.
* The :ref:`nrf:bluetooth_utp` sample describes how to use UTP with the HCI transport.
* The test procedures and the test cases that use DTM or UTP are described alongside the `Bluetooth Core Specification`_.

.. _softdevice_controller_utp_vs:

Unified Test Protocol Vendor Specific
*************************************

The UTP VS is a Nordic-specific extension of :ref:`UTP <softdevice_controller_utp>`.
It adds test features that are not available in the `Bluetooth Core Specification`_, and uses the same transports and methodology as UTP.

The `Bluetooth Core Specification`_, Vol 6, Part F, Section 5, allows vendors to extend UTP with three optional messages:

.. list-table::
   :header-rows: 1
   :widths: 40 15 45

   * - Message
     - Opcode
     - Direction
   * - ``UTP_Set_Vendor_Specific_Data`` (Section 5.3.13)
     - ``0xFF``
     - Tester to IUT, configuration.
   * - ``UTP_Vendor_Specific_Control`` (Section 5.4.5)
     - ``0xFE``
     - Tester to IUT, control.
   * - ``UTP_Report_Vendor_Specific_Data`` (Section 5.6.4)
     - ``0xFD``
     - IUT to tester, report.

The value field of each message starts with the Company ID, which is ``0x0059`` for Nordic Semiconductor.
It is followed by a one octet vendor opcode and the opcode-specific data.
The following table shows the format of a Nordic vendor specific message.
The Type and Length fields are the TLV header, and the remaining fields form the value:

.. table::
   :align: center

   +-----------+-----------+------------+---------------+----------------+
   | Type      | Length    | Company ID | Vendor opcode | Vendor message |
   +===========+===========+============+===============+================+
   | 1 octet   | 2 octets  | 2 octets   | 1 octet       | 0 to N octets  |
   +-----------+-----------+------------+---------------+----------------+

``Type``: 1 octet
  The message type: ``0xFF`` for configuration, ``0xFE`` for control, or ``0xFD`` for report.

``Length``: 2 octets
  The number of octets in the value field, that is, the Company ID, the vendor opcode, and the vendor message.
  The field is little endian.

``Company ID``: 2 octets
  ``0x0059`` for Nordic Semiconductor.

``Vendor opcode``: 1 octet
  The opcode of the vendor message, as listed in the vendor messages sections.

``Vendor message``: 0 to N octets
  The opcode-specific data.

The length covers the Company ID, the vendor opcode, and the vendor message, so the shortest valid value is three octets.
Multi-octet fields are little endian.
The vendor opcodes are shared between configuration (``0xFF``), control (``0xFE``), and report (``0xFD``) messages.
The message type determines how a vendor opcode is used.
A vendor opcode that is sent with a message type it is not defined for is invalid and rejected.
Vendor-specific and non-vendor-specific messages can be combined in a test.
Messages with an unknown Company ID or vendor opcode are rejected with ``UTP_Reject``.
If the tester enables the vendor specific reject mode with :ref:`UTP_VS_Set_Reject_Mode <utp_vs_set_reject_mode>`, the IUT sends ``UTP_VS_Reject`` instead, which also identifies the rejected vendor specific message.

Enabling UTP VS
===============

UTP VS requires :ref:`UTP <softdevice_controller_utp>`.
UTP VS is enabled with :kconfig:option:`CONFIG_BT_CTLR_SDC_UTP_VS_NORDIC`.

.. _utp_vs_vendor_messages:

Vendor messages
===============

The following table lists all vendor-specific messages that the |controller| supports.
All messages use the Company ID ``0x0059``.
The message type is the UTP opcode of the message that carries the vendor message.

.. vs_messages_table_begin

.. list-table::
   :header-rows: 1
   :widths: 10 40 15 35

   * - Vendor opcode
     - Message
     - Message type
     - Response
   * - ``0x01``
     - :ref:`UTP_VS_Query_Supported_Opcodes <utp_vs_query_supported_opcodes>`
     - ``0xFE`` (control)
     - ``UTP_Report_Vendor_Specific_Data`` or ``UTP_Reject``
   * - ``0x02``
     - :ref:`UTP_VS_Set_Packet_Payload <utp_vs_set_packet_payload>`
     - ``0xFF`` (configuration)
     - ``UTP_Accept`` or ``UTP_Reject``
   * - ``0x03``
     - :ref:`UTP_VS_Set_Frequency_Hopping_Range <utp_vs_set_frequency_hopping_range>`
     - ``0xFF`` (configuration)
     - ``UTP_Accept`` or ``UTP_Reject``
   * - ``0x04``
     - :ref:`UTP_VS_Set_Frequency_Hopping_Interval <utp_vs_set_frequency_hopping_interval>`
     - ``0xFF`` (configuration)
     - ``UTP_Accept`` or ``UTP_Reject``
   * - ``0x05``
     - :ref:`UTP_VS_Set_TX_Power_Level <utp_vs_set_tx_power_level>`
     - ``0xFF`` (configuration)
     - ``UTP_Accept`` or ``UTP_Reject``
   * - ``0x06``
     - :ref:`UTP_VS_Set_Frequency_Hopping_Distance <utp_vs_set_frequency_hopping_distance>`
     - ``0xFF`` (configuration)
     - ``UTP_Accept`` or ``UTP_Reject``
   * - ``0x07``
     - :ref:`UTP_VS_Set_Frequency_Hopping_Mode <utp_vs_set_frequency_hopping_mode>`
     - ``0xFF`` (configuration)
     - ``UTP_Accept`` or ``UTP_Reject``
   * - ``0x08``
     - :ref:`UTP_VS_Set_Frequency <utp_vs_set_frequency>`
     - ``0xFF`` (configuration)
     - ``UTP_Accept`` or ``UTP_Reject``
   * - ``0x09``
     - :ref:`UTP_VS_Set_RSSI_Reporting <utp_vs_set_rssi_reporting>`
     - ``0xFF`` (configuration)
     - ``UTP_Accept`` or ``UTP_Reject``
   * - ``0x0A``
     - :ref:`UTP_VS_Read_RSSI_Values <utp_vs_read_rssi_values>`
     - ``0xFE`` (control)
     - ``UTP_Accept`` or ``UTP_Reject``
   * - ``0x0B``
     - :ref:`UTP_VS_Report_RSSI_Values <utp_vs_report_rssi_values>`
     - ``0xFD`` (report)
     - None (sent by the IUT)
   * - ``0x0C``
     - :ref:`UTP_VS_Set_TX_Mode <utp_vs_set_tx_mode>`
     - ``0xFF`` (configuration)
     - ``UTP_Accept`` or ``UTP_Reject``
   * - ``0x0D``
     - :ref:`UTP_VS_Set_Reject_Mode <utp_vs_set_reject_mode>`
     - ``0xFF`` (configuration)
     - ``UTP_Accept`` or ``UTP_Reject``
   * - ``0x0E``
     - :ref:`UTP_VS_Set_PHY <utp_vs_set_phy>`
     - ``0xFF`` (configuration)
     - ``UTP_Accept`` or ``UTP_Reject``
   * - ``0x0F``
     - :ref:`UTP_VS_Read_Configuration <utp_vs_read_configuration>`
     - ``0xFE`` (control)
     - ``UTP_Report_Vendor_Specific_Data`` or ``UTP_Reject``

.. vs_messages_table_end

Each Nordic-specific message is described in its own section.
This includes the supported parameter values and the default values.
All multi-octet parameters are little endian.
A message with an invalid length or an invalid parameter value is rejected, see :ref:`utp_vs_responses`.

.. vs_messages_sections_begin

.. _utp_vs_query_supported_opcodes:

UTP_VS_Query_Supported_Opcodes
------------------------------

* Vendor opcode: ``0x01``
* Message type: ``0xFE`` (``UTP_Vendor_Specific_Control``)
* Response pairing:

  * Success: UTP_Report_Vendor_Specific_Data (0xFD) with the same company_id and vendor_opcode
  * Failure: UTP_Reject

Discovery command.
Returns a bitmap of Nordic vendor_opcode values supported by the IUT.
Opcodes are shared across configuration (0xFF), control (0xFE), and report (0xFD) UTP message types; the UTP opcode determines how each vendor_opcode is used.
Vendor_opcode 0xFF is reserved for future multi-octet opcode extension.

Hosts should send this before using opcodes whose bit is clear in the bitmap.
If the command is rejected, fall back to standard UTP only.

The message has no parameters.

The report contains the following parameter:

.. list-table::
   :header-rows: 1
   :widths: 20 10 70

   * - Parameter
     - Size
     - Description
   * - ``opcodes_bitmap``
     - 1 or more octets
     - Bitmap of supported vendor_opcode values. Length equals the full vendor_message;
       the enclosing UTP TLV Length sets the outer bound.
       Each bit maps to one vendor_opcode: bit 0 -> 0x00, bit 1 -> 0x01, and so forth across consecutive octets (LSB first within each octet).
       Bits beyond the highest assigned opcode should be zero.
       Hosts must accept shorter bitmaps and treat missing high opcodes as unsupported.

.. _utp_vs_set_packet_payload:

UTP_VS_Set_Packet_Payload
-------------------------

* Vendor opcode: ``0x02``
* Message type: ``0xFF`` (``UTP_Set_Vendor_Specific_Data``)
* Response pairing:

  * Success: UTP_Accept
  * Failure: UTP_Reject

The UTP_VS_Set_Packet_Payload message is used to set the packet payload to a vendor specific pattern.
This message is compatible with UTP_Set_Packet_Payload and can be used as a drop-in replacement: values 0x00-0x07 are identical to the ones defined for UTP_Set_Packet_Payload (`Bluetooth Core Specification`_, Vol 6, Part F, Section 5.3.2).
The vendor specific payload types are allocated at the upper end of the value range (0xFF downwards).
This configuration overrides any configuration set through the ``UTP_Set_Packet_Payload`` message, and the other way around.

.. list-table::
   :header-rows: 1
   :widths: 20 10 70

   * - Parameter
     - Size
     - Description
   * - ``payload``
     - 1 octet
     - Packet payload type.

       | ``0x00``: PRBS9 bit pattern.
       | ``0x01``: 11110000 bit pattern (LSB is the leftmost bit).
       | ``0x02``: 10101010 bit pattern (LSB is the leftmost bit).
       | ``0x03``: PRBS15 bit pattern.
       | ``0x04``: 11111111 bit pattern.
       | ``0x05``: 00000000 bit pattern.
       | ``0x06``: 00001111 bit pattern (LSB is the leftmost bit).
       | ``0x07``: 01010101 bit pattern (LSB is the leftmost bit).
       | ``0xFE``: IEEE 802.15.4 test pattern.
       | ``0xFF``: Unmodulated carrier / Continuous wave. No actual packets are being transmitted.

Default: The default of the UTP_Set_Packet_Payload is used (Repeated '10101010').

.. _utp_vs_set_frequency_hopping_range:

UTP_VS_Set_Frequency_Hopping_Range
----------------------------------

* Vendor opcode: ``0x03``
* Message type: ``0xFF`` (``UTP_Set_Vendor_Specific_Data``)
* Response pairing:

  * Success: UTP_Accept
  * Failure: UTP_Reject (for example, end frequency out of range or invalid payload length)

The UTP_VS_Set_Frequency_Hopping_Range message is used to define the end frequency (in MHz) used for frequency hopping during transmitter and receiver tests.
The start frequency is the frequency configured for the test (with UTP_Set_RF_Channel or UTP_VS_Set_Frequency).
The test hops from the start frequency towards the end frequency in steps of UTP_VS_Set_Frequency_Hopping_Distance and wraps around to the start frequency once the end frequency is exceeded.
The time spent on each frequency is configured with UTP_VS_Set_Frequency_Hopping_Interval.
The start frequency is not guaranteed to be the first frequency the test transmits or receives on.
The end frequency must be supported according to the datasheet of the chip.
The chip needs to support all intermediate frequencies.
The end frequency must be greater than the start frequency.
If the end frequency is set to 0, frequency hopping is disabled.

.. list-table::
   :header-rows: 1
   :widths: 20 10 70

   * - Parameter
     - Size
     - Description
   * - ``end_frequency``
     - 2 octets
     - End frequency in MHz or 0 to disable frequency hopping.

Default: The end frequency is 0 (frequency hopping is disabled).

.. _utp_vs_set_frequency_hopping_interval:

UTP_VS_Set_Frequency_Hopping_Interval
-------------------------------------

* Vendor opcode: ``0x04``
* Message type: ``0xFF`` (``UTP_Set_Vendor_Specific_Data``)
* Response pairing:

  * Success: UTP_Accept
  * Failure: UTP_Reject

The UTP_VS_Set_Frequency_Hopping_Interval message is used to define the maximum time in milliseconds spent on a given frequency before hopping to the next frequency in the range configured with UTP_VS_Set_Frequency_Hopping_Range.
If the interval is set to 0, the device hops to the next frequency after every packet.
Receiver tests and constant carrier transmitter tests have no packet timing to hop on, so they require a nonzero interval: UTP_Start_Test of such a test with frequency hopping and an interval of 0 is rejected.
When using OTA transport, a test is interrupted by the ACL connection events used for the OTA transport.
The time available for a test after an ACL connection event is from the end of the OTA exclusion period to the guard time before the next ACL connection event.
The guard time is at least 625 µs.
For receiver tests and continuous transmitter tests (constant carrier or back-to-back), as many hopping intervals as possible are fitted in this time.
For the best result, the hopping interval should not be longer than this time, that is the ACL connection interval minus the exclusion period minus the guard time.
This can also be achieved by updating the ACL connection interval.
With a longer hopping interval, the time spent on each frequency is not guaranteed to match the hopping interval.
This setting has no effect while frequency hopping is disabled.

.. list-table::
   :header-rows: 1
   :widths: 20 10 70

   * - Parameter
     - Size
     - Description
   * - ``interval_ms``
     - 1 octet
     - Maximum time on a frequency in milliseconds. 0 means hop after every packet.

Default: The default interval is 0 (hop after every packet).

.. _utp_vs_set_tx_power_level:

UTP_VS_Set_TX_Power_Level
-------------------------

* Vendor opcode: ``0x05``
* Message type: ``0xFF`` (``UTP_Set_Vendor_Specific_Data``)
* Response pairing:

  * Success: UTP_Accept
  * Failure: UTP_Reject (for example, TX power outside the valid range)

The UTP_VS_Set_TX_Power_Level message is used to set the transmit power of the IUT with a granularity of 0.01 dBm.
This message is compatible with UTP_Set_TX_Power_Level, which is defined in the `Bluetooth Core Specification`_, Vol 6, Part F, Section 5.3.11.
The only difference is the resolution: the TX power is given in units of 0.01 dBm instead of 1 dBm, and the values selecting the minimum and maximum TX power of the IUT are widened to 16 bits.
The valid range in dBm and the validation are identical to UTP_Set_TX_Power_Level.
This configuration overrides any configuration set through the ``UTP_Set_TX_Power_Level`` message, and the other way around.

.. list-table::
   :header-rows: 1
   :widths: 20 10 70

   * - Parameter
     - Size
     - Description
   * - ``tx_power_level``
     - 2 octets (signed)
     - TX power in units of 0.01 dBm, range –12700 (–127 dBm) to 2000 (+20 dBm).
       The actual TX power range of the IUT is device specific and is documented in the datasheet.
       If the requested TX power level is outside the range supported by the IUT, the nearest boundary value (minimum or maximum TX power of the IUT) is used.
       The special value 0x7FFE selects the minimum TX power of the IUT and 0x7FFF selects the maximum TX power of the IUT.

Default: The default of the UTP_Set_TX_Power_Level is used (maximum TX power of the IUT).

.. _utp_vs_set_frequency_hopping_distance:

UTP_VS_Set_Frequency_Hopping_Distance
-------------------------------------

* Vendor opcode: ``0x06``
* Message type: ``0xFF`` (``UTP_Set_Vendor_Specific_Data``)
* Response pairing:

  * Success: UTP_Accept
  * Failure: UTP_Reject

The UTP_VS_Set_Frequency_Hopping_Distance message is used to define the distance in MHz between consecutive frequencies when hopping through the range configured with UTP_VS_Set_Frequency_Hopping_Range.
A distance of 0 is invalid and is rejected.
This setting has no effect while frequency hopping is disabled.

.. list-table::
   :header-rows: 1
   :widths: 20 10 70

   * - Parameter
     - Size
     - Description
   * - ``distance_mhz``
     - 1 octet
     - Distance in MHz between consecutive frequencies when hopping.
       Must be non-zero.

Default: The default distance is 1 MHz.

.. _utp_vs_set_frequency_hopping_mode:

UTP_VS_Set_Frequency_Hopping_Mode
---------------------------------

* Vendor opcode: ``0x07``
* Message type: ``0xFF`` (``UTP_Set_Vendor_Specific_Data``)
* Response pairing:

  * Success: UTP_Accept
  * Failure: UTP_Reject (for example, unsupported mode or invalid payload length)

The UTP_VS_Set_Frequency_Hopping_Mode message is used to select the order in which the frequencies in the range configured with UTP_VS_Set_Frequency_Hopping_Range are visited.

* Sequential - The test hops from the start frequency towards the end frequency in steps of UTP_VS_Set_Frequency_Hopping_Distance and wraps around to the start frequency once the end frequency is exceeded.
* Random_PRBS9 - The next frequency is picked pseudo-randomly from the frequencies in the hopping range.
  The selection is driven by a PRBS9 sequence, so the resulting order is deterministic and identical on every run.
  One byte of the PRBS9 sequence is used per hop.
  Therefore, only the first 256 frequencies of the hopping range (start frequency plus up to 255 times UTP_VS_Set_Frequency_Hopping_Distance) can be selected.

This setting has no effect while frequency hopping is disabled.

.. list-table::
   :header-rows: 1
   :widths: 20 10 70

   * - Parameter
     - Size
     - Description
   * - ``mode``
     - 1 octet
     - Frequency hopping mode.

       | ``0x00``: Sequential order, in steps of the configured hopping distance. Default.
       | ``0x01``: Pseudo-random order.

Default: The default mode is sequential.

.. _utp_vs_set_frequency:

UTP_VS_Set_Frequency
--------------------

* Vendor opcode: ``0x08``
* Message type: ``0xFF`` (``UTP_Set_Vendor_Specific_Data``)
* Response pairing:

  * Success: UTP_Accept
  * Failure: UTP_Reject (for example, frequency out of range or invalid payload length)

The UTP_VS_Set_Frequency message is used to set the frequency (in MHz) used for transmitter and receiver tests directly, instead of with an RF channel index in UTP_Set_RF_Channel.
This makes frequencies available that cannot be reached with UTP_Set_RF_Channel, such as frequencies outside of the 2402-2480 MHz range.
UTP_Set_RF_Channel and UTP_VS_Set_Frequency set the same test parameter, so the message received last decides the frequency.

The available frequencies on a platform are described in its datasheet.

.. list-table::
   :header-rows: 1
   :widths: 20 10 70

   * - Parameter
     - Size
     - Description
   * - ``frequency``
     - 2 octets
     - Frequency in MHz.

Default: The frequency is 2402 MHz (UTP channel 0).

.. _utp_vs_set_rssi_reporting:

UTP_VS_Set_RSSI_Reporting
-------------------------

* Vendor opcode: ``0x09``
* Message type: ``0xFF`` (``UTP_Set_Vendor_Specific_Data``)
* Response pairing:

  * Success: UTP_Accept
  * Failure: UTP_Reject (for example, an unsupported reporting mode, or Command Disallowed over OTA)

The UTP_VS_Set_RSSI_Reporting message is used to configure whether the IUT continuously reports the received signal strength (RSSI) while a receiver test is running.
When reporting is enabled, the IUT sends the RSSI values to the tester in a UTP_Report_Vendor_Specific_Data (0xFD).
The value is encoded as described for that message.
Each report carries one or more RSSI samples, one for each received packet, in the order the packets were received.
Each sample consists of the frequency in MHz of the channel the packet was received on and the RSSI value, so the RSSI can be reported per frequency, for example during a receiver sweep with frequency hopping (see UTP_VS_Set_Frequency_Hopping_Range).
The IUT may combine the samples of several packets in one report to reduce the number of messages.
The mode applies from the next receiver test.
A receiver test that is already running is not affected.
The IUT sends a report once it has enough samples to fill it.
When the test is stopped with UTP_Stop_Test, the IUT sends the remaining samples in a last report, which may hold fewer samples than a full report, before the response to UTP_Stop_Test.
If the UTP transmit buffer has no room for it, the remaining samples are dropped.
Samples are not guaranteed to be delivered: the IUT drops samples if it receives packets faster than it can report them or if the UTP transmit buffer is full.
The reporting is only supported when the UTP messages are sent over HCI.
Over OTA, the IUT rejects the message with UTP_Reject (Command Disallowed).

.. list-table::
   :header-rows: 1
   :widths: 20 10 70

   * - Parameter
     - Size
     - Description
   * - ``mode``
     - 1 octet
     - RSSI reporting mode.

       | ``0x00``: RSSI reporting is disabled.
       | ``0x01``: Report the compensated RSSI in units of 0.001 dBm.
       | ``0x02``: Report the uncompensated RSSI in units of 0.001 dBm.

Default: RSSI reporting is disabled (none).

.. _utp_vs_read_rssi_values:

UTP_VS_Read_RSSI_Values
-----------------------

* Vendor opcode: ``0x0A``
* Message type: ``0xFE`` (``UTP_Vendor_Specific_Control``)
* Response pairing:

  * Success: UTP_Accept (0xFF) at once, followed by UTP_Report_Vendor_Specific_Data (0xFD) with the same company_id and vendor_opcode UTP_VS_Report_RSSI_Values (0x0B) when the measurement is finished. The report contains one RSSI sample.
  * Failure: UTP_Reject (for example, a test is running or the value_format is not supported)

The UTP_VS_Read_RSSI_Values message is used to read the received signal strength (RSSI) measured by the IUT on the configured frequency and PHY.
The IUT takes one RSSI sample in a dedicated radio event, which it schedules together with its other radio activity, so the measurement can be delayed.
The value_format field selects whether the reported value is compensated or uncompensated (raw).
The IUT rejects the message while a receiver or transmitter test is running or while an earlier measurement is not finished.
If the RSSI cannot be read, the IUT reports the RSSI 127 dBm (127000).
The tester may send the message again if an error is reported.
Continuous reporting is configured with UTP_VS_Set_RSSI_Reporting and uses the UTP_VS_Report_RSSI_Values message.

.. list-table::
   :header-rows: 1
   :widths: 20 10 70

   * - Parameter
     - Size
     - Description
   * - ``value_format``
     - 1 octet
     - Compensation of the reported RSSI.

       | ``0x00``: Compensated RSSI in units of 0.001 dBm.
       | ``0x01``: Uncompensated RSSI in units of 0.001 dBm.

The report contains the following parameters:

.. list-table::
   :header-rows: 1
   :widths: 20 10 70

   * - Parameter
     - Size
     - Description
   * - ``frequency``
     - 2 octets
     - Frequency in MHz of the channel the sample was taken on.
   * - ``rssi``
     - 4 octets (signed)
     - Reported RSSI as a signed little-endian integer, in units of 0.001 dBm.
       A value of 127000 (127 dBm) means that the RSSI could not be read.

.. _utp_vs_report_rssi_values:

UTP_VS_Report_RSSI_Values
-------------------------

* Vendor opcode: ``0x0B``
* Message type: ``0xFD`` (``UTP_Report_Vendor_Specific_Data``)

The UTP_VS_Report_RSSI_Values message is sent by the IUT to the tester to report the received signal strength (RSSI) continuously while a receiver test is running.
It is only sent when RSSI reporting is enabled with UTP_VS_Set_RSSI_Reporting, which is only supported over HCI, and is not a response to a tester message.
The message carries one or more RSSI samples, one for each received packet, in the order the packets were received.
Each sample consists of the channel frequency the packet was received on and the RSSI value, which makes it possible to report the RSSI per frequency, for example during a receiver sweep with frequency hopping.
The IUT may combine the samples of several packets in one message to reduce the number of messages.
The number of samples is given by the length of the message.
A message carries at most 8 samples.
Samples can be lost if the IUT cannot report them fast enough, so the tester must not assume one sample per received packet.
The values are compensated or uncompensated (raw), according to the configured reporting mode.
The message is also the report of UTP_VS_Read_RSSI_Values, with a single sample.
If the RSSI of that one-shot measurement could not be read, the RSSI is 127 dBm (127000).
An immediate reading can be requested at any time with UTP_VS_Read_RSSI_Values.

The report contains the following parameter:

.. list-table::
   :header-rows: 1
   :widths: 20 10 70

   * - Parameter
     - Size
     - Description
   * - ``samples``
     - 1 or more ``rssi_sample`` entries
     - Reported RSSI samples, oldest first.

Each ``rssi_sample`` entry of ``samples`` contains the following parameters:

.. list-table::
   :header-rows: 1
   :widths: 20 10 70

   * - Parameter
     - Size
     - Description
   * - ``frequency``
     - 2 octets
     - Frequency in MHz of the channel the packet was received on.
   * - ``rssi``
     - 4 octets (signed)
     - Reported RSSI as a signed little-endian integer, in units of 0.001 dBm.
       A value of 127000 (127 dBm) means that the RSSI could not be read.

.. _utp_vs_set_tx_mode:

UTP_VS_Set_TX_Mode
------------------

* Vendor opcode: ``0x0C``
* Message type: ``0xFF`` (``UTP_Set_Vendor_Specific_Data``)
* Response pairing:

  * Success: UTP_Accept
  * Failure: UTP_Reject (for example, unsupported mode or invalid payload length)

The UTP_VS_Set_TX_Mode message is used to select how the IUT schedules the packets of a transmitter test, which determines the duty cycle of the transmission.

* Regular - The IUT sends one packet per packet interval, as defined for the UTP transmitter test.
* Back-to-back - The IUT sends the packets back-to-back.
  The transmission of the next packet is started immediately after the previous transmission ended, resulting in the highest possible duty cycle.

The mode applies to all transmitter tests started after the message was accepted.
It has no effect on receiver tests or with the unmodulated carrier payload type.

For the OTA transport, the duty cycle is reduced by the time needed for the ACL connection.

.. list-table::
   :header-rows: 1
   :widths: 20 10 70

   * - Parameter
     - Size
     - Description
   * - ``mode``
     - 1 octet
     - Transmit mode.

       | ``0x00``: One packet per packet interval. Default.
       | ``0x01``: Back-to-back packets, minimal gap between the end of one packet and the start of the next.

Default: The default mode is regular.

.. _utp_vs_set_reject_mode:

UTP_VS_Set_Reject_Mode
----------------------

* Vendor opcode: ``0x0D``
* Message type: ``0xFF`` (``UTP_Set_Vendor_Specific_Data``)
* Response pairing:

  * Success: UTP_Accept
  * Failure: UTP_Reject (for example, unsupported mode or invalid payload length)

The UTP_VS_Set_Reject_Mode message is used to select the format of the UTP_Reject (0x13) messages sent by the IUT.
The UTP_Reject message defined in the `Bluetooth Core Specification`_, Vol 6, Part F, Section 5.5.2 only carries the opcode of the rejected message and the error code.
When the tester sends a vendor specific message, the opcode is 0xFF or 0xFE for every vendor_opcode, so the tester cannot tell which vendor specific message was rejected.
When the vendor specific reject mode is enabled, the IUT sends the UTP_VS_Reject message instead of the UTP_Reject message.
It uses the same opcode (0x13) and adds the company_id and the vendor_opcode of the rejected message after the fields of the UTP_Reject message.
The IUT uses it for all rejected messages, both the ones defined by the `Bluetooth Core Specification`_ and the vendor specific ones.
When the IUT rejects a message defined by the `Bluetooth Core Specification`_, the company_id field is 0x0000 and the vendor_opcode field is 0x00.
The mode applies to the responses to all messages received after the message was accepted.
If this message is rejected, the reject is sent in the mode that was in effect before.

.. list-table::
   :header-rows: 1
   :widths: 20 10 70

   * - Parameter
     - Size
     - Description
   * - ``mode``
     - 1 octet
     - Reject mode.

       | ``0x00``: Send UTP_Reject as defined by the Bluetooth Core Specification. Default.
       | ``0x01``: Send UTP_VS_Reject, which identifies the rejected vendor specific message.

Default: The vendor specific reject mode is disabled.

.. _utp_vs_set_phy:

UTP_VS_Set_PHY
--------------

* Vendor opcode: ``0x0E``
* Message type: ``0xFF`` (``UTP_Set_Vendor_Specific_Data``)
* Response pairing:

  * Success: UTP_Accept
  * Failure: UTP_Reject (for example, unsupported PHY)

The UTP_VS_Set_PHY message is used to set the PHY of the IUT to a vendor specific PHY.
This message is compatible with UTP_Set_PHY and can be used as a drop-in replacement: the lower values are identical to the ones defined for UTP_Set_PHY (`Bluetooth Core Specification`_, Vol 6, Part F, Section 5.3.1).
The vendor specific PHYs are allocated at the upper end of the value range (0xFF downwards).
This configuration overrides any configuration set through the ``UTP_Set_PHY`` message, and the other way around.

.. list-table::
   :header-rows: 1
   :widths: 20 10 70

   * - Parameter
     - Size
     - Description
   * - ``phy``
     - 1 octet
     - PHY type.

       | ``0x01``: LE 1M PHY.
       | ``0x02``: LE 2M PHY.
       | ``0x03``: LE Coded PHY with S=8 data coding.
       | ``0x04``: LE Coded PHY with S=2 data coding.
       | ``0xFF``: 1 Mbit/s Nordic proprietary PHY.
       | ``0xFE``: 2 Mbit/s Nordic proprietary PHY.
       | ``0xFD``: 250 kbit/s Nordic proprietary PHY (deprecated).
       | ``0xFC``: 250 kbit/s IEEE 802.15.4 PHY.

Default: The default of the UTP_Set_PHY is used.

.. _utp_vs_read_configuration:

UTP_VS_Read_Configuration
-------------------------

* Vendor opcode: ``0x0F``
* Message type: ``0xFE`` (``UTP_Vendor_Specific_Control``)
* Response pairing:

  * Success: UTP_Report_Vendor_Specific_Data (0xFD) with the same company_id and vendor_opcode
  * Failure: UTP_Reject (for example, the vendor_message is not empty)

The UTP_VS_Read_Configuration message is used to read back the test parameters configured in the IUT.
Parameters that have not been set retain their default values.
The message is allowed at any time, also while a test is running.
The report is 23 octets long.

.. note::
   The order of the parameters in the report is not guaranteed to be sorted by opcode in future revisions.
   New UTP test parameters will be appended to the end of the report.

The message has no parameters.

The report contains the following parameters:

.. list-table::
   :header-rows: 1
   :widths: 20 10 70

   * - Parameter
     - Size
     - Description
   * - ``frequency``
     - 2 octets
     - Test frequency in MHz. Set with UTP_Set_RF_Channel (2402 MHz + RF channel) or
       UTP_VS_Set_Frequency.
   * - ``packet_payload``
     - 1 octet
     - Packet payload, as in UTP_Set_Packet_Payload. The vendor specific payloads are
       reported with the values of UTP_VS_Set_Packet_Payload.
   * - ``payload_length``
     - 2 octets
     - Payload length in octets.
   * - ``phy``
     - 1 octet
     - PHY, as in UTP_Set_PHY. The Nordic vendor specific PHYs are reported with the
       values of UTP_VS_Set_PHY.
   * - ``cte_length``
     - 1 octet
     - CTE length in microseconds, 0 if CTE is not used.
   * - ``cte_type``
     - 1 octet
     - CTE type, as in UTP_Set_CTE_Type.
   * - ``packet_count``
     - 4 octets
     - Number of packets of a transmitter test.
   * - ``tx_power_level``
     - 2 octets (signed)
     - TX power in units of 0.01 dBm, or 0x7FFE (minimum) or 0x7FFF (maximum) of the
       IUT, as in UTP_VS_Set_TX_Power_Level.
   * - ``ota_exclusion_period``
     - 1 octet
     - OTA exclusion period in units of 625 microseconds.
   * - ``hopping_end_frequency``
     - 2 octets
     - End frequency of the frequency hopping range in MHz, 0 if hopping is disabled.
   * - ``hopping_interval``
     - 1 octet
     - Frequency hopping interval in milliseconds, 0 hops after every packet.
   * - ``hopping_distance``
     - 1 octet
     - Frequency hopping distance in MHz.
   * - ``hopping_mode``
     - 1 octet
     - Frequency hopping mode, as in UTP_VS_Set_Frequency_Hopping_Mode.
   * - ``rssi_reporting_mode``
     - 1 octet
     - RSSI reporting mode, as in UTP_VS_Set_RSSI_Reporting.
   * - ``tx_mode``
     - 1 octet
     - Transmit mode, as in UTP_VS_Set_TX_Mode.
   * - ``reject_mode``
     - 1 octet
     - Reject mode, as in UTP_VS_Set_Reject_Mode.

.. vs_messages_sections_end

.. _utp_vs_responses:

Responses
=========

The following rules apply to the responses of the IUT:

* Configuration messages (``0xFF``) are answered with ``UTP_Accept`` or ``UTP_Reject``.
  The specification does not define a vendor-specific report for configuration.
* Control messages (``0xFE``) are answered with either ``UTP_Accept`` (the action has no return data), or ``UTP_Report_Vendor_Specific_Data`` (the action returns data).
  The IUT never sends both for the same message.
  Failures are answered with ``UTP_Reject``.
* An unknown Company ID, vendor opcode, or message type is rejected with the error ``0x11`` (Unsupported Feature or Parameter Value).
* An invalid length or field is rejected with the error ``0x12`` (Invalid HCI Command Parameters).
* ``UTP_Reset`` clears all vendor-specific configuration.
  The supported vendor opcodes do not change.

Further reading
===============

* The vendor-specific UTP messages are defined in the `Bluetooth Core Specification`_, Vol 6, Part F, Section 5.3.13, Section 5.4.5, and Section 5.6.4.
* The :ref:`nrf:bluetooth_utp` sample includes a host script that can send the vendor-specific messages.
