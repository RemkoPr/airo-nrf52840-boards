// Serial servo bus driver for the Halberd v3 (Feetech SCS/STS protocol).
//
// The bus is one wire: SERVO_BUS_TX pulls it low through Q8/Q9 and SERVO_BUS_RX (= D4) reads it,
// so every byte sent is heard again as an echo. The nRF52840 UARTE1 is driven directly (TX =
// SERVO_BUS_TX, RX = SERVO_BUS_RX) with EasyDMA, because the normal Serial class loses bytes at
// 1 Mbaud. All of that is kept in here, so a sketch only needs the four calls below.

#pragma once
#include <Arduino.h>

class ServoBus {
public:
  // txPin drives the sink (SERVO_BUS_TX), rxPin reads the bus (SERVO_BUS_RX = D4)
  void begin(int txPin, int rxPin, unsigned long baud = 1000000UL);

  bool ping(uint8_t id);                        // true if the servo answered
  int  readPosition(uint8_t id);                // 0..4095, or -1 if there was no valid answer
  bool setPosition(uint8_t id, uint16_t pos);   // 0..4095, true if the servo acknowledged

private:
  int  transfer(const uint8_t* tx, int txLen, int replyLen, uint32_t timeoutMs);
  int  command(uint8_t id, uint8_t instr, const uint8_t* params, int n, int replyParams, uint8_t* reply);
  uint8_t _rx[64];
  uint8_t _tx[32];
};
