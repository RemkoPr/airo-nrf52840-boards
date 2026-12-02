// Halberd v3: RS-485 passthrough with switchable 120 ohm termination, using the ArduinoRS485
// library (Arduino IDE: Sketch > Include Library > Manage Libraries > "ArduinoRS485").
//
// Type a line in the serial monitor (115200) and press enter: it is sent over RS-485. Whatever
// arrives on the RS-485 bus is printed. Connect A/B to a second RS-485 device (another Halberd
// running this sketch, or a USB-RS485 adapter).
//
// The HALBERD_V3 variant already points the library's RS485 object at the transceiver (Serial2,
// DE pin = RS485_DE), so RS485.beginTransmission() / endTransmission() handle the driver enable.
// RS485_TERM high switches 120 ohm between A and B.
// Special lines:  /term on   /term off   (termination also switches itself off after 60 s)

#include <ArduinoRS485.h>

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
  RS485.beginTransmission();
  RS485.print(text);
  RS485.print(LINE_ENDING);
  RS485.endTransmission();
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
  pinMode(RS485_TERM, OUTPUT); digitalWrite(RS485_TERM, LOW);
  RS485.begin(RS485_BAUD);
  Serial.println("RS-485 passthrough. Type a line + enter to send it. /term on, /term off");
}

void loop() {
  if (RS485.available()) {
    Serial.print("received: ");
    uint32_t t0 = millis();
    while (millis() - t0 < 20) {                       // collect one burst
      if (RS485.available()) { Serial.write(RS485.read()); t0 = millis(); }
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
