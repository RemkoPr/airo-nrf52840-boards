// Halberd v3: talk to a Feetech serial servo over the servo bus (J7.3). See README.md.
// The low-level bus code is in ServoBus.cpp.

#include "ServoBus.h"

#define SERVO_ID   1             // change to the ID of your servo
#define SERVO_BAUD 1000000UL     // change to the baud rate of your servo

ServoBus bus;

void setup() {
  Serial.begin(115200);
  while (!Serial) {}
  bus.begin(SERVO_BUS_TX, SERVO_BUS_RX, SERVO_BAUD);
  Serial.println("Servo bus test. p = ping, r = read position, + / - = move a little");
}

void loop() {
  if (!Serial.available()) return;
  char c = Serial.read();

  if (c == 'p') {
    Serial.println(bus.ping(SERVO_ID) ? "servo answered" : "no answer");
  }
  if (c == 'r') {
    int pos = bus.readPosition(SERVO_ID);
    if (pos < 0) Serial.println("no answer");
    else Serial.println(pos);
  }
  if (c == '+' || c == '-') {
    int pos = bus.readPosition(SERVO_ID);
    if (pos < 0) { Serial.println("no answer"); return; }
    pos = constrain(pos + (c == '+' ? 100 : -100), 0, 4095);
    bus.setPosition(SERVO_ID, pos);
    Serial.print("moving to "); Serial.println(pos);
  }
}
