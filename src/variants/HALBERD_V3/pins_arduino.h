#pragma once
#include <stdint.h>
#include <macros.h>

#ifndef __PINS_ARDUINO__
#define __PINS_ARDUINO__

#define ANALOG_CONFIG

/* Analog reference options 
 * Different possibilities available combining Reference and Gain
 */
enum _AnalogReferenceMode
{
  AR_VDD,         // 3.3 V
  AR_INTERNAL,    // 0.6 V
  AR_INTERNAL1V2, // 1.2 V
  AR_INTERNAL2V4  // 2.4 V
};

/* Analog acquisition time options */
enum _AnalogAcquisitionTime
{
  AT_3_US,         
  AT_5_US,    
  AT_10_US, // Default value
  AT_15_US,
  AT_20_US,  
  AT_40_US  
};

// Frequency of the board main oscillator
#define VARIANT_MAINOSC (32768ul)

// Master clock frequency
#define VARIANT_MCK     (64000000ul)

// Pins
// ----

// Number of pins defined in PinDescription array
#ifdef __cplusplus
extern "C" unsigned int PINCOUNT_fn();
#endif
#define PINS_COUNT           (PINCOUNT_fn())
#define NUM_DIGITAL_PINS     (40u)
#define NUM_ANALOG_INPUTS    (8u)
#define NUM_ANALOG_OUTPUTS   (0u)

/* ---------------------------------------------------------------------------
 * HALBERD V3 pin index map (NINA-B301-00B / nRF52840).
 * Index 0..29 keep the HALBERD_V2 numbering so existing sketches still build.
 * Ports are cross-checked against production/netlist.ipc + NINA-B3 datasheet
 * table 8.
 *
 *   0..3    D0..D3      servo/head lines, 3V3 side of U3/U4 level shifters
 *                       -> J15.1..4 = S0..S3 at 5V. Out / PWM / UART.
 *   4       D4          J7.3 = SERVO_BUS_RX, Q9 can sink it (see SERVO_BUS_TX), push-pull HIGH is guarded
 *   5,6     D5,D6       I2C2: J7.2 = SCL2, J7.1 = SDA2        (ODS had these swapped)
 *   7..13   D7..D13     plain 3V3 tool I/O on J8 (D7 P1.13, D8 P1.12, D9 P1.11,
 *                       D10 P1.10, D11 P1.03, D12 P1.15, D13 P1.14)
 *   14..16  D14..D16    SPI SCK=J4.2, MOSI=J4.1(=SCL1), MISO=J3.2(=SDA1)
 *   17..24  A0..A7      ADC 0..3.3V on J8 (no on-board divider)
 *   25..27  LED_R/G/B   ACTIVE-HIGH (write 1 / analogWrite>0 to light)
 *   28,29   EN_I2C1/2   pull-up de-bias switches, LOW = pull-ups connected (measured: PNP switch)
 *   30..33  RS485_TX/RX/DE/TERM_CTRL      NEW in v3
 *   34      SERVO_BUS_TX active-LOW sink driver for D4          NEW in v3
 *   35..39  spare pads 4, 8, 29, 35, 36 (pad 8 = SWO, 29 = NFC2) NEW in v3
 *
 * Not in the table on purpose: module pad 31 (/Logic/VBUS_filtered) is the
 * nRF52840 dedicated VBUS pad - it has no GPIO, so USB presence is inferred from
 * the USB stack, never from digitalRead().
 * ------------------------------------------------------------------------- */

extern PinName digitalPinToPinName(pin_size_t P);

// LEDs
// ----
#define LED_R (25u)
#define LED_G (26u)
#define LED_B (27u)
#define LED_BUILTIN LED_G

// Analog pins
// -----------
#define PIN_A0 (17u)
#define PIN_A1 (18u)
#define PIN_A2 (19u)
#define PIN_A3 (20u)
#define PIN_A4 (21u)
#define PIN_A5 (22u)
#define PIN_A6 (23u)
#define PIN_A7 (24u)
static const uint8_t A0  = PIN_A0;
static const uint8_t A1  = PIN_A1;
static const uint8_t A2  = PIN_A2;
static const uint8_t A3  = PIN_A3;
static const uint8_t A4  = PIN_A4;
static const uint8_t A5  = PIN_A5;
static const uint8_t A6  = PIN_A6;
static const uint8_t A7  = PIN_A7;
#define ADC_RESOLUTION 12

// Digital pins
// -----------
#define D0  (0u)
#define D1  (1u)
#define D2  (2u)
#define D3  (3u)
#define D4  (4u)
#define D5  (5u)
#define D6  (6u)
#define D7  (7u)
#define D8  (8u)
#define D9  (9u)
#define D10 (10u)
#define D11 (11u)
#define D12 (12u)
#define D13 (13u)
#define D14 (14u)
#define D15 (15u)
#define D16 (16u)


/*
 * Serial interfaces
 */
// Serial (EDBG)
#define PIN_SERIAL_RX (13ul)
#define PIN_SERIAL_TX (12ul)

// SPI
#define PIN_SPI_MISO  (16u)
#define PIN_SPI_MOSI  (15u)
#define PIN_SPI_SCK   (14u)
#define PIN_SPI_SS    (11u)

static const uint8_t SS   = PIN_SPI_SS;   // SPI Slave SS not used. Set here only for reference.
static const uint8_t MOSI = PIN_SPI_MOSI;
static const uint8_t MISO = PIN_SPI_MISO;
static const uint8_t SCK  = PIN_SPI_SCK;

// Wire
#define PIN_WIRE_SDA        (16u)
#define PIN_WIRE_SCL        (15u)

#define PIN_WIRE1_SDA       (6u)
#define PIN_WIRE1_SCL       (5u)

#define PIN_ENABLE_WIRE_PULLUP      (28u)   // EN_I2C1: LOW = R3/R5 (J3/J4 bus) tied to 3V3 (measured, PNP)
#define PIN_ENABLE_WIRE1_PULLUP     (29u)   // EN_I2C2: LOW = R7/R8 (J7 bus) tied to 3V3 (measured, PNP)

// ---- New in HALBERD_V3: RS-485 + servo bus + spares ---------------------
#define RS485_TX            (30u)   // P0.21 -> U5 DI
#define RS485_RX            (31u)   // P0.23 <- U5 RO
#define RS485_DE            (32u)   // P0.22 -> U5 DE + /RE (RECEIVE when LOW, R24 pulls it LOW)
#define RS485_TERM          (33u)   // P0.19 -> U6 SSR LED: HIGH = 120R between A/B. Never idle HIGH!
#define SERVO_BUS_TX        (34u)   // P0.12 -> Q8/Q9 sink for D4. ACTIVE-LOW, idle HIGH via R23
#define SERVO_BUS_RX        (D4)    // P0.27 = J7.3, the servo bus line itself (idles HIGH via R22); same pin as D4
#define SPARE_4             (35u)   // P0.16  (module pad 4)  free GPIO. NOT ADC-capable (AINs are P0.02..05, P0.28..31)
// NOTE: module pad 31 (schematic /Logic/VBUS_filtered) is a DEDICATED, non-GPIO VBUS sense
// pin on the NINA-B301 - the firmware cannot read it. USB presence is inferred from the USB
// peripheral itself (SerialUSB:: operator bool / dtr), never from a GPIO.
#define SPARE_8             (36u)   // P1.00  (module pad 8)  SWO/TRACE_D0 - conflicts with a debug probe
#define SPARE_29            (37u)   // P0.10  (module pad 29) NFC2 - keep NFC disabled
#define SPARE_35            (38u)   // P1.01  (module pad 35)
#define SPARE_36            (39u)   // P1.02  (module pad 36)

// Servo/head aliases (3V3 side; the 5V side is on J15 as S0..S3)
#define SERVO1  D0
#define SERVO2  D1
#define SERVO3  D2
#define SERVO4  D3

#define EN_I2C1 PIN_ENABLE_WIRE_PULLUP
#define EN_I2C2 PIN_ENABLE_WIRE1_PULLUP

// Electrical rules:
//  * D7..D13 (J8) and D5/D6/D4 (J7) and D14/D15/D16 (J3/J4) are PLAIN 3.3V GPIO - input
//    or output, NOT 5V tolerant, no on-board buffering, and J8 has no power pins.
//  * D4 can be driven push-pull HIGH only while SERVO_BUS_TX is not pulling it low (see
//    variantPinGuard() in variant.cpp). With SERVO_BUS_TX low, D4 is released instead.
//  * RS-485: use SerialRS485 (= Serial2) and drive RS485_DE HIGH while sending, LOW to receive.
//  * LEDs are active-HIGH. SERVO1..4 are the 3.3V side of the J15 level shifters.
// These serial port names are intended to allow libraries and architecture-neutral
// sketches to automatically default to the correct port name for a particular type
// of use.  For example, a GPS module would normally connect to SERIAL_PORT_HARDWARE_OPEN,
// the first hardware serial port whose RX/TX pins are not dedicated to another use.
//
// SERIAL_PORT_MONITOR        Port which normally prints to the Arduino Serial Monitor
//
// SERIAL_PORT_USBVIRTUAL     Port which is USB virtual serial
//
// SERIAL_PORT_LINUXBRIDGE    Port which connects to a Linux system via Bridge library
//
// SERIAL_PORT_HARDWARE       Hardware serial port, physical RX & TX pins.
//
// SERIAL_PORT_HARDWARE_OPEN  Hardware serial ports which are open for use.  Their RX & TX
//                            pins are NOT connected to anything by default.
#define SERIAL_PORT_USBVIRTUAL      SerialUSB
#define SERIAL_PORT_MONITOR         SerialUSB
#define SERIAL_PORT_HARDWARE        Serial1
#define SERIAL_PORT_HARDWARE_OPEN   Serial1


// Mbed specific defines
#define SERIAL_HOWMANY		2
#define SERIAL1_TX			(digitalPinToPinName(PIN_SERIAL_TX))
#define SERIAL1_RX			(digitalPinToPinName(PIN_SERIAL_RX))
// Serial2 = the RS-485 transceiver (U5). Serial1 stays on D12/D13 as on HALBERD_V2.
#define SERIAL2_TX			(digitalPinToPinName(RS485_TX))
#define SERIAL2_RX			(digitalPinToPinName(RS485_RX))
#define SerialRS485			Serial2
// Defaults for the ArduinoRS485 library, so its global RS485 object works on this board as is.
// /RE is wired to DE, so there is no separate RE pin.
#define RS485_SERIAL_PORT		Serial2
#define RS485_DEFAULT_TX_PIN		RS485_TX
#define RS485_DEFAULT_DE_PIN		RS485_DE
#define RS485_DEFAULT_RE_PIN		(-1)

#define SERIAL_CDC			1
#define HAS_UNIQUE_ISERIAL_DESCRIPTOR
#define BOARD_VENDORID		0x0 //0x2341
#define BOARD_PRODUCTID		0x0 //0x805a
#define BOARD_NAME		"AIRO Halberd v3"

#define DFU_MAGIC_SERIAL_ONLY_RESET   0xb0

#define WIRE_HOWMANY		2

#define I2C_SDA				(digitalPinToPinName(PIN_WIRE_SDA))
#define I2C_SCL				(digitalPinToPinName(PIN_WIRE_SCL))
#define I2C_SDA1			(digitalPinToPinName(PIN_WIRE1_SDA))
#define I2C_SCL1			(digitalPinToPinName(PIN_WIRE1_SCL))

#define SPI_HOWMANY			1

#define SPI_MISO			(digitalPinToPinName(PIN_SPI_MISO))
#define SPI_MOSI			(digitalPinToPinName(PIN_SPI_MOSI))
#define SPI_SCK				(digitalPinToPinName(PIN_SPI_SCK))

#define digitalPinToPort(P)		(digitalPinToPinName(P)/32)

uint8_t getUniqueSerialNumber(uint8_t* name);
void _ontouch1200bps_();

#endif //__PINS_ARDUINO__

// ---------------------------------------------------------------------------
// Boot pin states: variant.cpp::initVariant() puts every pin in its safe state first,
// then shows a short rainbow on the RGB LED, as HALBERD_V2 did.
// ---------------------------------------------------------------------------
