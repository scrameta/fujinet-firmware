#ifdef PINMAP_MEGAXE

/* The FPGA implements the SD-card-facing SPI device. No card-detect signal is
 * required: FujiNet attempts to mount it during startup. */
#define PIN_CARD_DETECT         GPIO_NUM_NC // fnSystem.h
#define PIN_CARD_DETECT_FIX     GPIO_NUM_NC // fnSystem.h

#define PIN_SD_HOST_CS          GPIO_NUM_5  // U34 pad 29, FPGA SPI CS
#define PIN_SD_HOST_MISO        GPIO_NUM_19 // U34 pad 31, FPGA SPI MISO
#define PIN_SD_HOST_MOSI        GPIO_NUM_23 // U34 pad 37, FPGA SPI MOSI
#define PIN_SD_HOST_SCK         GPIO_NUM_18 // U34 pad 30, FPGA SPI SCK

/* UART */
#define PIN_UART0_RX            GPIO_NUM_3  // U34 pad 34, STM32 USART6 TX
#define PIN_UART0_TX            GPIO_NUM_1  // U34 pad 35, STM32 USART6 RX
#define PIN_UART1_RX            GPIO_NUM_NC
#define PIN_UART1_TX            GPIO_NUM_NC
// SIO signal names are from the Atari computer's perspective: its DATA_OUT is
// FujiNet's receive input, and its DATA_IN is FujiNet's transmit output.
#define PIN_UART2_RX            GPIO_NUM_22 // U34 pad 36, SIO DATA_OUT
#define PIN_UART2_TX            GPIO_NUM_25 // U34 pad 10, SIO DATA_IN

/* Buttons (none are fitted on the MegaXE) */
#define PIN_BUTTON_A            GPIO_NUM_NC
#define PIN_BUTTON_B            GPIO_NUM_NC
#define PIN_BUTTON_C            GPIO_NUM_NC

/* LEDs */
#define PIN_LED_WIFI            GPIO_NUM_NC // led.cpp
#define PIN_LED_BUS             GPIO_NUM_NC

#define PIN_LED_BT              GPIO_NUM_NC

/* Atari SIO Pins */
#define PIN_INT                 GPIO_NUM_32 // U34 pad 8, SIO EXT INTERRUPT
#define PIN_PROC                GPIO_NUM_27 // U34 pad 12, SIO PROCEED
#define PIN_CKO                 GPIO_NUM_4  // U34 pad 26, SIO CLOCK_OUT
#define PIN_CKI                 GPIO_NUM_21 // U34 pad 33, SIO CLOCK_IN
#define PIN_MTR                 GPIO_NUM_35 // U34 pad 7, SIO MOTOR
#define PIN_CMD                 GPIO_NUM_33 // U34 pad 9, SIO COMMAND

/* Audio Output */
#define PIN_DAC1                GPIO_NUM_26 // U34 pad 11, audio SIO

#include "atari-common.h"
#include "common.h"

#endif /* PINMAP_MEGAXE */
