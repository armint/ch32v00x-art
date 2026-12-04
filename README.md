# CH32V00x-ArT Library

The **CH32V00x-ArT** library provides reusable components that bridge the **libArT** utility library and the **ch32v00x-system** HAL. It specifically implements stream abstractions for serial communication on WCH CH32V microcontrollers.

## Features

- **Interrupt-driven Serial I/O**: Efficient, non-blocking serial communication using the libArT `RingBuffer` (`utils/RingBuffer.h`).
- **Stream Implementation**: Implements `art::Writable` and `art::Readable` interfaces from `libArT`.
- **Debug Utilities**:
    - `DebugSerial`: Buffered, interrupt-driven serial output for logging.
    - `BasicDebugSerial`: Minimal, blocking serial output for early boot or low-resource scenarios.
- **Full Duplex Support**: `Serial` for simultaneous transmit and receive.
- **USB device controller**: `Ch32UsbDeviceController` runs the libArT USB stack on the USBHS of the CH32V30X (high speed or full speed).

## Core Components

- `SerialWritable`: Buffered UART transmission using interrupts.
- `SerialReadable`: Buffered UART reception using interrupts.
- `DebugSerial`: High-level wrapper for serial debugging.
- `BlockingSerialWritable`: Simple polling-based UART transmission. `flush()` returns when the last byte is fully sent (TXE and TC set).
- `Serial`: Combines buffered reading and writing.

The names agree with [libart-stm32](https://github.com/armint/libart-stm32) where possible. A class that does the same job has the same name. A class that does a different job has a different name.

`DebugSerial`, `BasicDebugSerial` and `Serial` use USART1 at 115200 baud. The pins come from `Usart1Pins.h`: TX PD5 and RX PD6 on CH32V00X, TX PA9 and RX PA10 on CH32V20X and CH32V30X.

On CH32V00X, `useUsart1PinsPC0PC1()` moves USART1 to TX PC0 and RX PC1 with the AFIO remap. This frees PD5 and PD6. Call it before `initialize()`. Your code must turn on the port C clock.

## Dependencies

- **art-core**: Provides the base `Readable` and `Writable` interfaces and the `RingBuffer` for the serial buffers.
- **ch32v00x-system**: Provides peripheral access to USART and GPIO. Use a version that has `hw::GpioPin`, `getUptimeTicks()` and, on CH32V00X, `hw::Afio`: commit [`76ee53c`](https://github.com/armint/ch32v00x-system/commit/76ee53cf07cbf2f67c5b0a307b07d6ef1e64312d) on `main` (PR #57) or later.

## Timestamps

`timestamp_in_ms()` returns the time of the SysTick (system tick timer) in `ch32v00x-system`. This is the millisecond clock that libArT uses for timeouts.

The application must start the SysTick with `SysTick_Config(SystemCoreClock / 1000)`, which gives a 1 ms tick. Without this call, the tick does not advance and libArT timeouts never expire.

## Usage in CMake

This library is intended to be used as a dependency in the `ch32v00x-examples` project or other projects using these MCUs.

```cmake
add_subdirectory(dependencies/ch32v00x-art)
target_link_libraries(${PROJECT_NAME} PRIVATE ch32v00x-art)
```

## License

ch32v00x-art uses the MIT license. See [LICENSE](LICENSE).

## Host tests

`tests/` has the host tests of `Ch32UsbDeviceController`. They use a fake `hw::UsbDevice` and the real libArT USB stack. Set `LIBART_DIR` to a libArT checkout:

```
cmake -S tests -B build-host -DLIBART_DIR=<libArT checkout>
cmake --build build-host
ctest --test-dir build-host --output-on-failure
```
