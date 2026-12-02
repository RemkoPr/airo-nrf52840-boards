// Halberd v3: RS-485 passthrough with switchable 120 ohm termination.
//
// Type a line in the serial monitor (115200) and press enter: it is sent over RS-485. Whatever
// arrives on the RS-485 bus is printed. Connect A/B to a second RS-485 device (another Halberd
// running this sketch, or a USB-RS485 adapter).
//
// SerialRS485 (= Serial2) is the transceiver. RS485_DE high = transmit, low = receive (it also
// gates /RE, so we do not hear our own bytes). RS485_TERM high switches 120 ohm between A and B.
// Special lines:  /term on   /term off   (termination also switches itself off after 60 s)

#include "Arduino.h"

#define RS485_BAUD  115200
#define LINE_ENDING "\n"          // appended to every line that is sent, "" for none

static bool termOn = false;
static uint32_t termSince = 0;
static String line;

static void setTermination(bool on) {
  termOn = on;
  termSince = millis();
  digitalWrite(RS485_TERM, on ? HIGH : LOW);
  Serial.println(on ? "termination ON (120 ohm)" : "termination OFF");
}

static void sendLine(const String& text) {
  String out = text + LINE_ENDING;
  digitalWrite(RS485_DE, HIGH);
  SerialRS485.write((const uint8_t*)out.c_str(), out.length());
  SerialRS485.flush();
  delayMicroseconds(11UL * 1000000UL / RS485_BAUD);   // let the last stop bit leave the driver
  digitalWrite(RS485_DE, LOW);
  Serial.print("sent: "); Serial.println(text);
}

static void handleLine(const String& text) {
  if (text == "/term on") setTermination(true);
  else if (text == "/term off") setTermination(false);
  else sendLine(text);
}

void setup() {
  Serial.begin(115200);
  while (!Serial) {}
  pinMode(RS485_DE, OUTPUT);   digitalWrite(RS485_DE, LOW);
  pinMode(RS485_TERM, OUTPUT); digitalWrite(RS485_TERM, LOW);
  SerialRS485.begin(RS485_BAUD);
  Serial.println("RS-485 passthrough. Type a line + enter to send it. /term on, /term off");
}

void loop() {
  if (SerialRS485.available()) {
    Serial.print("received: ");
    uint32_t t0 = millis();
    while (millis() - t0 < 20) {                       // collect one burst
      if (SerialRS485.available()) { Serial.write(SerialRS485.read()); t0 = millis(); }
    }
    Serial.println();
  }
  while (Serial.available()) {
    char c = Serial.read();
    if (c == '\n' || c == '\r') {
      if (line.length()) handleLine(line);
      line = "";
    } else {
      line += c;
    }
  }
  if (termOn && millis() - termSince > 60000UL) setTermination(false);
}
