#pragma once

#include <peripherals/GpioPin.h>

// USART1 pins of DebugSerial, BasicDebugSerial and Serial.
// CH32V00X: TX PD5, RX PD6. After useUsart1PinsPC0PC1(): TX PC0, RX PC1.
// CH32V20X and CH32V30X: TX PA9, RX PA10.
#if defined(CH32V003) || defined(CH32V002) || defined(CH32V006)
#include <Afio.h>

namespace detail {
inline bool usart1OnPC0PC1 = false;
} // namespace detail

// Moves USART1 to TX PC0 and RX PC1 with the AFIO remap, for example to free
// PD5 and PD6. Call it before initialize(). Your code turns on the port C clock.
inline void useUsart1PinsPC0PC1() {
   hw::Afio::remapUsart1(hw::Afio::Usart1Remap::TxPC0RxPC1);
   detail::usart1OnPC0PC1 = true;
}

inline hw::GpioPin usart1TxPin() {
   if(detail::usart1OnPC0PC1) {
      return { GPIOC, 0 };
   }
   return { GPIOD, 5 };
}
inline hw::GpioPin usart1RxPin() {
   if(detail::usart1OnPC0PC1) {
      return { GPIOC, 1 };
   }
   return { GPIOD, 6 };
}
#elif defined(CH32V20x_D8W) || defined(CH32V20x_D8) || defined(CH32V20x_D6) || defined(CH32V30x_D8C)
inline hw::GpioPin usart1TxPin() {
   return { GPIOA, 9 };
}
inline hw::GpioPin usart1RxPin() {
   return { GPIOA, 10 };
}
#else
#error "Usart1Pins.h: no USART1 pins for this device"
#endif
