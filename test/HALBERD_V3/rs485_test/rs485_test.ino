// Halberd v3: RS-485 transceiver and switchable 120 ohm termination.
//
// SerialRS485 (= Serial2) is the transceiver. RS485_DE high = transmit, low = receive (it also
// gates /RE, so we do not hear our own bytes). RS485_TERM high switches 120 ohm between A and B.
//
// Connect A/B to a second RS-485 device (another Halberd, or a USB-RS485 adapter) and open the
// serial monitor at 115200. Type:  s = send a line    t = termination on/off
// Everything received on the bus is printed. Termination is only needed at the ends of a long
// bus; it switches itself off after 60 s so it is never left on by accident.

#include "Arduino.h"

#define RS485_BAUD 115200

static bool termOn = false;
static uint32_t termSince = 0;
static uint32_t counter = 0;

static void setTermination(bool on) {
  termOn = on;
  termSince = millis();
  digitalWrite(RS485_TERM, on ? HIGH : LOW);
  Serial.println(on ? "termination ON (120 ohm)" : "termination OFF");
}

static void sendLine() {
  char msg[32];
  int n = snprintf(msg, sizeof(msg), "HALBERD %lu\n", (unsigned long)counter++);
  digitalWrite(RS485_DE, HIGH);
  SerialRS485.write((const uint8_t*)msg, n);
  SerialRS485.flush();
  delayMicroseconds(11UL * 1000000UL / RS485_BAUD);   // let the last stop bit leave the driver
  digitalWrite(RS485_DE, LOW);
  Serial.print("sent: "); Serial.print(msg);
}

void setup() {
  Serial.begin(115200);
  while (!Serial) {}
  pinMode(RS485_DE, OUTPUT);   digitalWrite(RS485_DE, LOW);
  pinMode(RS485_TERM, OUTPUT); digitalWrite(RS485_TERM, LOW);
  SerialRS485.begin(RS485_BAUD);
  Serial.println("RS-485 test. s = send a line, t = termination on/off");
}

void loop() {
  while (SerialRS485.available()) {
    Serial.print("received: ");
    uint32_t t0 = millis();
    while (millis() - t0 < 20) {                       // collect one burst
      if (SerialRS485.available()) { Serial.write(SerialRS485.read()); t0 = millis(); }
    }
    Serial.println();
  }
  while (Serial.available()) {
    char c = Serial.read();
    if (c == 's') sendLine();
    if (c == 't') setTermination(!termOn);
  }
  if (termOn && millis() - termSince > 60000UL) setTermination(false);
}
