#include "Arduino.h"
#include "pinDefinitions.h"

/* wiring_analog variables definition */
/* Flag to indicate whether the ADC config has been changed from the default one */
bool isAdcConfigChanged = false;

/* 
 * Configuration used for all the active ADC channels, it is initialized with the mbed default values
 * When it is changed, all the ADC channels are reconfigured accordingly 
 */
analogin_config_t adcCurrentConfig = {
    .resistor_p = NRF_SAADC_RESISTOR_DISABLED,
    .resistor_n = NRF_SAADC_RESISTOR_DISABLED,
    .gain       = NRF_SAADC_GAIN1_4,
    .reference  = NRF_SAADC_REFERENCE_VDD4,
    .acq_time   = NRF_SAADC_ACQTIME_10US,
    .mode       = NRF_SAADC_MODE_SINGLE_ENDED,
    .burst      = NRF_SAADC_BURST_DISABLED,
    .pin_p      = NRF_SAADC_INPUT_DISABLED,
    .pin_n      = NRF_SAADC_INPUT_DISABLED
};

void analogReference(uint8_t mode)
{
  nrf_saadc_reference_t reference = NRF_SAADC_REFERENCE_VDD4;
  nrf_saadc_gain_t gain = NRF_SAADC_GAIN1_4;
  if (mode == AR_VDD) {
    reference = NRF_SAADC_REFERENCE_VDD4;
    gain = NRF_SAADC_GAIN1_4;
  } else if (mode == AR_INTERNAL) {
    reference = NRF_SAADC_REFERENCE_INTERNAL;
    gain = NRF_SAADC_GAIN1;
  } else if (mode == AR_INTERNAL1V2) {
    reference = NRF_SAADC_REFERENCE_INTERNAL;
    gain = NRF_SAADC_GAIN1_2;
  } else if (mode == AR_INTERNAL2V4) {
    reference = NRF_SAADC_REFERENCE_INTERNAL;
    gain = NRF_SAADC_GAIN1_4;
  }
  adcCurrentConfig.reference = reference;
  adcCurrentConfig.gain = gain;
  analogUpdate();
}

void analogAcquisitionTime(uint8_t time)
{
  nrf_saadc_acqtime_t acqTime = NRF_SAADC_ACQTIME_10US;
  if (time == AT_3_US) {
    acqTime = NRF_SAADC_ACQTIME_3US;
  } else if (time == AT_5_US) {
    acqTime = NRF_SAADC_ACQTIME_5US;
  } else if (time == AT_10_US) {
    acqTime = NRF_SAADC_ACQTIME_10US;
  } else if (time == AT_15_US) {
    acqTime = NRF_SAADC_ACQTIME_15US;
  } else if (time == AT_20_US) {
    acqTime = NRF_SAADC_ACQTIME_20US;
  } else if (time == AT_40_US) {
    acqTime = NRF_SAADC_ACQTIME_40US;
  }
  adcCurrentConfig.acq_time = acqTime;
  analogUpdate();
}

AnalogPinDescription g_AAnalogPinDescription[] = {
    // A0..A7 = net A0..A7 -> module pad -> port (verified in docs/HARDWARE_FACTS.md)
  { P0_5,  NULL },    // A0  pad 27  AIN3   J8.1
  { P0_4,  NULL },    // A1  pad 25  AIN2   J8.6
  { P0_30, NULL },    // A2  pad 24  AIN6   J8.11
  { P0_29, NULL },    // A3  pad 23  AIN5   J8.2
  { P0_31, NULL },    // A4  pad 20  AIN7   J8.7
  { P0_2,  NULL },    // A5  pad 18  AIN0   J8.12
  { P0_28, NULL },    // A6  pad 17  AIN4   J8.3
  { P0_3,  NULL }     // A7  pad 16  AIN1   J8.8
};

PinDescription g_APinDescription[] = {
  // D0 - D16  (servo/head 3V3 side, tool digital lines, SPI+I2C1 header)
  { P0_6,  NULL, NULL, NULL },     // D0 = SERVO1 -> J15.1 S0 via U3 | (0u)
  { P0_25, NULL, NULL, NULL },     // D1 = SERVO2 -> J15.2 S1 via U3
  { P0_9,  NULL, NULL, NULL },     // D2 = SERVO3 -> J15.3 S2 via U4
  { P0_24, NULL, NULL, NULL },     // D3 = SERVO4 -> J15.4 S3 via U4
  { P0_27, NULL, NULL, NULL },     // D4  J7.3  Q9 can sink it, R22 pull-up (push-pull HIGH is guarded, see variantPinGuard)
  { P0_15, NULL, NULL, NULL },     // D5  SCL2 / J7.2
  { P0_14, NULL, NULL, NULL },     // D6  SDA2 / J7.1
  { P1_13, NULL, NULL, NULL },     // D7  J8.13   plain 3V3 GPIO
  { P1_12, NULL, NULL, NULL },     // D8  J8.4    plain 3V3 GPIO
  { P1_11, NULL, NULL, NULL },     // D9  J8.9    plain 3V3 GPIO
  { P1_10, NULL, NULL, NULL },     // D10 J8.14   plain 3V3 GPIO
  { P1_3,  NULL, NULL, NULL },     // D11 J8.5    plain 3V3 GPIO (default SPI CS)
  { P1_15, NULL, NULL, NULL },     // D12 J8.10   plain 3V3 GPIO (UART TX pad)
  { P1_14, NULL, NULL, NULL },     // D13 J8.15   plain 3V3 GPIO (UART RX pad)
  { P0_11, NULL, NULL, NULL },     // D14 SCK     J4.2
  { P1_9,  NULL, NULL, NULL },     // D15 MOSI/SCL1 J4.1
  { P1_8,  NULL, NULL, NULL },     // D16 MISO/SDA1 J3.2

  // A0 - A7 at 17..24 (duplicate rows so analogRead(index) and digital xref agree)
  { P0_5,  NULL, NULL, NULL },     // A0 | (17u)
  { P0_4,  NULL, NULL, NULL },     // A1
  { P0_30, NULL, NULL, NULL },     // A2
  { P0_29, NULL, NULL, NULL },     // A3
  { P0_31, NULL, NULL, NULL },     // A4
  { P0_2,  NULL, NULL, NULL },     // A5
  { P0_28, NULL, NULL, NULL },     // A6
  { P0_3,  NULL, NULL, NULL },     // A7

  // RGB LED, ACTIVE-HIGH (3V3 -> LED -> R -> NMOS drain, gate = these pads)
  { P0_17, NULL, NULL, NULL },     // LED_R | (25u)
  { P0_20, NULL, NULL, NULL },     // LED_G
  { P0_13, NULL, NULL, NULL },     // LED_B   (also the SWO/TRACE pad: keep TRACECONFIG=0)

  // I2C pull-up de-bias switches (LOW = pull-ups connected, measured on hardware). No external bias -> float at reset.
  { P0_7,  NULL, NULL, NULL },     // EN_I2C1 -> R3/R5 (Wire: J3/J4)
  { P0_26, NULL, NULL, NULL },     // EN_I2C2 -> R7/R8 (Wire1: J7)

  // ---- new in HALBERD_V3: RS-485 transceiver side (U5, 3V3 powered) ----
  { P0_21, NULL, NULL, NULL },     // RS485_TX  -> U5 DI          | (30u)
  { P0_23, NULL, NULL, NULL },     // RS485_RX  <- U5 RO
  { P0_22, NULL, NULL, NULL },     // RS485_DE  -> U5 DE + /RE (LOW = receive, R24 pulls LOW)
  { P0_19, NULL, NULL, NULL },     // RS485_TERM-> U6 SSR LED (HIGH = 120R R25 in, keep current!)

  // ---- new in HALBERD_V3: servo/head bus driver ----
  { P0_12, NULL, NULL, NULL },     // SERVO_BUS_TX sinks D4 via Q8/Q9, ACTIVE-LOW, idle HIGH | (34u)

  // ---- new in HALBERD_V3: spare pads (module pads 4, 8, 29, 35, 36) ----
  { P0_16, NULL, NULL, NULL },     // SPARE_4       pad 4   free GPIO
  { P1_0,  NULL, NULL, NULL },     // SPARE_8   | (36u) module pad 8  SWO - conflicts w/ debug probe
  { P0_10, NULL, NULL, NULL },     // SPARE_29          pad 29  NFC2 - keep NFC disabled
  { P1_1,  NULL, NULL, NULL },     // SPARE_35          pad 35
  { P1_2,  NULL, NULL, NULL }      // SPARE_36          pad 36
};
static_assert(sizeof(g_APinDescription) / sizeof(g_APinDescription[0]) == NUM_DIGITAL_PINS,
              "NUM_DIGITAL_PINS in pins_arduino.h must match g_APinDescription");

extern "C" {
  unsigned int PINCOUNT_fn() {
    return (sizeof(g_APinDescription) / sizeof(g_APinDescription[0]));
  }
}

#include "nrf_rtc.h"
#include "nrf_uarte.h"
#include "nrf_uart.h"
#include "nrf_gpio.h"

// D4 is the servo-bus line: SERVO_BUS_TX sinks it through Q9 when LOW, so driving D4 push-pull HIGH
// at the same time is a short. The core calls this before pinMode(OUTPUT), digitalWrite and
// analogWrite touch a pin (level: 1 drive high, 0 drive low, -1 becomes an output with its latch).
//  * D4 HIGH while SERVO_BUS_TX is low: D4 is released (input, R22 pulls it up) and the write skipped.
//  * SERVO_BUS_TX going low while D4 is driven HIGH: D4 is released first.
// A released D4 stays an input until the sketch calls pinMode(D4, OUTPUT) again. Only these three
// functions are guarded; a UART or PWM peripheral wired to SERVO_BUS_TX directly is not.
bool variantPinGuard(int pin, int level);

static bool pinIsOutput(int pin) {
  const uint32_t p = digitalPinToPinName(pin);
  return ((p < 32 ? NRF_P0->DIR : NRF_P1->DIR) >> (p & 31)) & 1;
}
static bool latchIsHigh(int pin) {
  const uint32_t p = digitalPinToPinName(pin);
  return ((p < 32 ? NRF_P0->OUT : NRF_P1->OUT) >> (p & 31)) & 1;
}

bool variantPinGuard(int pin, int level) {
  if (pin == D4) {
    const bool high = level > 0 || (level < 0 && latchIsHigh(D4));
    if (high && pinIsOutput(SERVO_BUS_TX) && !latchIsHigh(SERVO_BUS_TX)) {
      pinMode(D4, INPUT);
      return false;
    }
  } else if (pin == SERVO_BUS_TX) {
    const bool low = level == 0 || (level < 0 && !latchIsHigh(SERVO_BUS_TX));
    if (low && pinIsOutput(D4) && latchIsHigh(D4)) {
      pinMode(D4, INPUT);
    }
  }
  return true;
}

// Same as HALBERD_V2: a short rainbow on the RGB LED shows at power-up that the application started.
// The pins are put in the safe state first and returned to plain LOW outputs afterwards, so the
// animation does not keep PWM channels attached.
static void rainbowRGB() {
  for (int i = 0; i < 896; i += 16) {
    if (i < 128) {
      analogWrite(LED_R, i);
    } else if (i < 256) {
      analogWrite(LED_R, 256 - i);
      analogWrite(LED_G, i - 128);
    } else if (i < 384) {
      analogWrite(LED_G, 384 - i);
      analogWrite(LED_B, i - 256);
    } else if (i < 512) {
      analogWrite(LED_B, 512 - i);
      analogWrite(LED_R, i - 384);
    } else if (i < 640) {
      analogWrite(LED_R, 640 - i);
      analogWrite(LED_G, i - 512);
    } else if (i < 768) {
      analogWrite(LED_G, 768 - i);
      analogWrite(LED_B, i - 640);
    } else {
      analogWrite(LED_B, 896 - i);
    }
    delay(10);
  }
  // Remove the PwmOut objects to free the PWM channels
  analogWrite(LED_R, -1);
  analogWrite(LED_G, -1);
  analogWrite(LED_B, -1);
  const uint8_t leds[3] = { LED_R, LED_G, LED_B };
  for (uint8_t i = 0; i < 3; i++) { pinMode(leds[i], OUTPUT); digitalWrite(leds[i], LOW); }
}

void initVariant() {

  // Errata Nano33BLE - I2C pullup is controlled by the SWO pin.
  // Configure the TRACEMUX to disable routing SWO signal to pin.
  NRF_CLOCK->TRACECONFIG = 0;

  // FIXME: bootloader enables interrupt on COMPARE[0], which we don't handle
  // Disable it here to avoid getting stuck when OVERFLOW irq is triggered
  nrf_rtc_event_disable(NRF_RTC1, NRF_RTC_INT_COMPARE0_MASK);
  nrf_rtc_int_disable(NRF_RTC1, NRF_RTC_INT_COMPARE0_MASK);

  // ---- HALBERD_V3 early safe state ----
  //  * RGB LEDs are ACTIVE-HIGH and their FET gates have no pull resistors, so they float
  //    at reset and can glow from any stray charge -> drive all three LOW first.
  //  * EN_I2C1/EN_I2C2 gate the bus pull-up bias through an NMOS switch; they float at
  //    reset, which leaves the I2C buses un-biased. Drive HIGH (connected).
  //  * RS485_DE ties DE and ~RE together and is pulled LOW externally (R24) = receive mode.
  //    Drive LOW explicitly so the bus is never left mid-frame.
  //  * RS485_TERM_CTRL drives the LED of a solid-state relay that switches a 120R
  //    terminator in. That is a continuous current path, so it must be driven LOW
  //    (terminated off) as early as possible and only ever pulsed by a measurement.
  //  * SERVO_BUS_TX is ACTIVE-LOW: HIGH releases the sink that pulls D4 to ground.
  //    Driving it HIGH at boot is what keeps D4 usable as a plain line.
  //  * D4 is left as an input here (its R22 pull-up makes it read HIGH).
  const uint8_t leds[3]     = { LED_R, LED_G, LED_B };
  for (uint8_t i = 0; i < 3; i++) { pinMode(leds[i], OUTPUT); digitalWrite(leds[i], LOW); }

  pinMode(PIN_ENABLE_WIRE_PULLUP,  OUTPUT); digitalWrite(PIN_ENABLE_WIRE_PULLUP,  HIGH);
  pinMode(PIN_ENABLE_WIRE1_PULLUP, OUTPUT); digitalWrite(PIN_ENABLE_WIRE1_PULLUP, HIGH);

  pinMode(RS485_DE,   OUTPUT); digitalWrite(RS485_DE,   LOW);   // RX mode, matches R24
  pinMode(RS485_TERM, OUTPUT); digitalWrite(RS485_TERM, LOW);   // terminator off
  nrf_gpio_pin_set(digitalPinToPinName(SERVO_BUS_TX));              // latch HIGH before it becomes an output
  pinMode(SERVO_BUS_TX, OUTPUT); digitalWrite(SERVO_BUS_TX, HIGH); // D4 released

  // Everything else (D0..D16, A0..A7, spares) is left as a high-impedance input so that a
  // header pin can be driven from the outside without fighting the MCU.
  for (uint8_t p = 0; p <= D16; p++) { pinMode(p, INPUT); }
  pinMode(D4, INPUT);                       // never an output at boot
  pinMode(SERVO_BUS_TX, OUTPUT); digitalWrite(SERVO_BUS_TX, HIGH);

  rainbowRGB();
  delay(100);

  // Disable UARTE0 which is initially enabled by the bootloader
  nrf_uarte_task_trigger(NRF_UARTE0, NRF_UARTE_TASK_STOPRX);
  while (!nrf_uarte_event_check(NRF_UARTE0, NRF_UARTE_EVENT_RXTO)) ;
  NRF_UARTE0->ENABLE = 0;
  NRF_UART0->ENABLE = 0;

  NRF_PWM_Type* PWM[] = {
    NRF_PWM0, NRF_PWM1, NRF_PWM2
#ifdef NRF_PWM3
    ,NRF_PWM3
#endif
  };

  for (unsigned int i = 0; i < (sizeof(PWM)/sizeof(PWM[0])); i++) {
    PWM[i]->ENABLE = 0;
    PWM[i]->PSEL.OUT[0] = 0xFFFFFFFFUL;
  }
}

static void utox8(uint32_t val, uint8_t* s) {
  for (int i = 0; i < 16; i=i+2) {
    int d = val & 0XF;
    val = (val >> 4);

    s[15 - i -1] = d > 9 ? 'A' + d - 10 : '0' + d;
    s[15 - i] = '\0';
  }
}

uint8_t getUniqueSerialNumber(uint8_t* name) {
  #define SERIAL_NUMBER_WORD_0  NRF_FICR->DEVICEADDR[1]
  #define SERIAL_NUMBER_WORD_1  NRF_FICR->DEVICEADDR[0]

  utox8(SERIAL_NUMBER_WORD_0, &name[0]);
  utox8(SERIAL_NUMBER_WORD_1, &name[16]);

  return 32;
}

void _ontouch1200bps_() {
  __disable_irq();
  NRF_POWER->GPREGRET = DFU_MAGIC_SERIAL_ONLY_RESET;
  NVIC_SystemReset();
}
