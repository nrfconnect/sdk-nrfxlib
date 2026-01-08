# nrfxlib APIs

## Introduction

The nrfxlib library provides a set of APIs from Nordic Semiconductor for
developing applications on nRF Series wireless connectivity devices.

It offers a collection of low-level and hardware-accelerated libraries
designed to optimize performance and simplify the development of
applications involving wireless communication and connectivity.

The library is structured as a set of independent components, each focusing
on specific functionality such as cryptography, networking, protocol stacks,
and hardware abstraction.

---

## Main API categories

### Cryptographic libraries

Use the Arm CryptoCell CC310 and CC312 libraries and the nrf_oberon library
as cryptographic backends for the Nordic Security Module.

### SoftDevice Controller

Use the SoftDevice Controller as the Bluetooth Low Energy controller for
Nordic Semiconductor devices that support Bluetooth.

### MPSL (Multiprotocol Service Layer)

Access common services for single and multiprotocol implementations, such as
timeslot management and radio coexistence.

### Modem library

Develop cellular IoT applications on the nRF91 Series using the Modem
library, which also provides the GNSS interface and modem firmware updates.

### IEEE 802.15.4 radio driver

Implement the IEEE 802.15.4 functionality for low-rate wireless personal
area networks.

### NFC (Near Field Communication)

Transfer small amounts of data wirelessly between two devices using the NFC
Type 2 and Type 4 Tag libraries.

### LC3 (Low Complexity Communication Codec)

Encode and decode audio using the LC3 codec defined in the Bluetooth LE
Audio specifications.

### Distance Measurement

Measure the distance between nRF52 and nRF53 Series devices.

### nRF Fuel Gauge

Predict the battery state of charge and related metrics from battery
measurements made by Power Management ICs (PMICs).

### nRF RPC (Remote procedure call)

Enable inter-processor communication on Nordic Semiconductor SoCs through
function call serialization.

### Soft peripherals

Emulate hardware peripherals using the Fast Lightweight Peripheral Processor
(FLPR).
