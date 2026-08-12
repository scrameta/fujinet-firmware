#ifdef PINMAP_MEGAXE

/* SD Card */
#define PIN_CARD_DETECT         GPIO_NUM_NC // fnSystem.h
#define PIN_CARD_DETECT_FIX     GPIO_NUM_NC // fnSystem.h

#define PIN_SD_HOST_CS          GPIO_NUM_5  // fnFsSD.cpp
#define PIN_SD_HOST_MISO        GPIO_NUM_19
#define PIN_SD_HOST_MOSI        GPIO_NUM_23
#define PIN_SD_HOST_SCK         GPIO_NUM_18

/* UART */
//#define PIN_UART0_RX            GPIO_NUM_25  // fnUART.cpp
//#define PIN_UART0_TX            GPIO_NUM_22
//#define PIN_UART1_RX            GPIO_NUM_NC
//#define PIN_UART1_TX            GPIO_NUM_NC
//#define PIN_UART2_RX            GPIO_NUM_3
//#define PIN_UART2_TX            GPIO_NUM_1
#define PIN_UART0_RX            GPIO_NUM_3  // fnUART.cpp
#define PIN_UART0_TX            GPIO_NUM_1
#define PIN_UART1_RX            GPIO_NUM_NC
#define PIN_UART1_TX            GPIO_NUM_NC
#define PIN_UART2_RX            GPIO_NUM_25
#define PIN_UART2_TX            GPIO_NUM_22

/* Buttons */
//#define PIN_BUTTON_C            GPIO_NUM_NC

/* LEDs */
#define PIN_LED_WIFI            GPIO_NUM_NC // led.cpp
#define PIN_LED_BUS             GPIO_NUM_NC

// pins 12-15 are used to interface with the JTAG debugger
// so leave them alone if we're using JTAG
//#if !defined(JTAG)
//#define PIN_LED_BT              GPIO_NUM_3
//#else
#define PIN_LED_BT              GPIO_NUM_NC
//#endif

/* C64 IEC Pins */
// Reset line is available
// #define IEC_HAS_RESET
// #define PIN_IEC_RESET           GPIO_NUM_14
#define PIN_IEC_ATN             GPIO_NUM_38
#define PIN_IEC_CLK_IN          GPIO_NUM_39
#define PIN_IEC_CLK_OUT         GPIO_NUM_40
#define PIN_IEC_DATA_IN         GPIO_NUM_41
#define PIN_IEC_DATA_OUT        GPIO_NUM_42
#define PIN_IEC_SRQ             GPIO_NUM_2 // FujiLoaf

/* Atari SIO Pins */
#define PIN_INT                 GPIO_NUM_32 // sio.h
#define PIN_PROC                GPIO_NUM_27
#define PIN_CKO                 GPIO_NUM_4
#define PIN_CKI                 GPIO_NUM_21
#define PIN_MTR                 GPIO_NUM_35
#define PIN_CMD                 GPIO_NUM_33

/* Audio Output */
#define PIN_DAC1                GPIO_NUM_26 //GPIO_NUM_NC

#include "iec-common.h"
#include "atari-common.h"
#include "common.h"

#endif /* PINMAP_MEGAXE */

