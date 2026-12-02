// Halberd v3: serial servo bus (Feetech SCS/STS protocol) on J7.3.
//
// The bus is one wire. SERVO_BUS_TX pulls it low through Q8/Q9, SERVO_BUS_RX (= D4) reads it, so
// every byte we send is heard again as an echo. This sketch drives the nRF52840 UARTE1 directly
// (TX = SERVO_BUS_TX, RX = SERVO_BUS_RX): the normal Serial class loses bytes at 1 Mbaud.
//
// Connect a Feetech servo (bus pin on J7.3, supply and ground as for the servo) and open the
// serial monitor at 115200. Type: p = ping, r = read position, + / - = move a little.
// Change SERVO_ID and SERVO_BAUD below to match the servo (STS default: ID 1, 1 Mbaud).

#include "Arduino.h"

#define SERVO_ID   1
#define SERVO_BAUD 1000000UL

static NRF_UARTE_Type* const SBU = NRF_UARTE1;
static uint8_t rxBuf[64];
static uint8_t txBuf[32];

static void busBegin() {
  digitalWrite(SERVO_BUS_TX, HIGH);                 // idle: sink off, D4 released
  pinMode(SERVO_BUS_TX, OUTPUT);
  SBU->ENABLE = UARTE_ENABLE_ENABLE_Disabled;
  SBU->PSEL.TXD = digitalPinToPinName(SERVO_BUS_TX);
  SBU->PSEL.RXD = digitalPinToPinName(SERVO_BUS_RX);
  SBU->PSEL.RTS = 0xFFFFFFFF;
  SBU->PSEL.CTS = 0xFFFFFFFF;
  SBU->BAUDRATE = (uint32_t)((((uint64_t)SERVO_BAUD << 32) / 16000000ULL + 0x800) & 0xFFFFF000ULL);
  SBU->CONFIG = 0;
  SBU->ENABLE = UARTE_ENABLE_ENABLE_Enabled;
}

// Sends one frame and collects everything on the bus until it has txLen + replyLen bytes or
// timeoutMs has passed. Returns the number of bytes received (echo included).
static int transfer(const uint8_t* tx, int txLen, int replyLen, uint32_t timeoutMs) {
  const int expect = txLen + replyLen;
  memcpy(txBuf, tx, txLen);
  SBU->EVENTS_ENDRX = 0; SBU->EVENTS_RXTO = 0; SBU->EVENTS_ENDTX = 0;
  SBU->RXD.PTR = (uint32_t)rxBuf;  SBU->RXD.MAXCNT = expect;
  SBU->TXD.PTR = (uint32_t)txBuf;  SBU->TXD.MAXCNT = txLen;
  SBU->TASKS_STARTRX = 1;
  SBU->TASKS_STARTTX = 1;
  uint32_t t0 = millis();
  while (!SBU->EVENTS_ENDRX && millis() - t0 < timeoutMs) {}
  if (!SBU->EVENTS_ENDRX) {
    SBU->TASKS_STOPRX = 1;
    while (!SBU->EVENTS_RXTO) {}
    while (!SBU->EVENTS_ENDRX) {}
  }
  SBU->TASKS_STOPTX = 1;
  return SBU->RXD.AMOUNT;
}

// Request: FF FF ID LEN INSTR PARAM... CHK, CHK = ~(ID + LEN + INSTR + PARAMs).
static int frame(uint8_t id, uint8_t instr, const uint8_t* p, int n, uint8_t* out) {
  out[0] = 0xFF; out[1] = 0xFF; out[2] = id; out[3] = n + 2; out[4] = instr;
  uint8_t sum = id + out[3] + instr;
  for (int i = 0; i < n; i++) { out[5 + i] = p[i]; sum += p[i]; }
  out[5 + n] = ~sum;
  return 6 + n;
}

// Returns the number of parameter bytes in the reply (>= 0) or -1 if there was no valid reply.
static int command(uint8_t instr, const uint8_t* p, int n, int replyParams, uint8_t* reply) {
  uint8_t tx[32];
  int txLen = frame(SERVO_ID, instr, p, n, tx);
  int got = transfer(tx, txLen, 6 + replyParams, 20);
  if (got < txLen + 6 || memcmp(rxBuf, tx, txLen) != 0) { return -1; }
  const uint8_t* r = rxBuf + txLen;              // skip our own echo
  uint8_t sum = r[2] + r[3] + r[4];
  for (int i = 0; i < replyParams; i++) { reply[i] = r[5 + i]; sum += r[5 + i]; }
  if (r[0] != 0xFF || r[1] != 0xFF || r[2] != SERVO_ID || (uint8_t)~sum != r[5 + replyParams]) return -1;
  return replyParams;
}

static void ping() {
  uint8_t dummy[1];
  Serial.println(command(0x01, nullptr, 0, 0, dummy) == 0 ? "ping: servo answered" : "ping: no answer");
}

static int readPosition() {
  uint8_t p[2] = { 0x38, 2 }, v[2];            // present position, 2 bytes
  if (command(0x02, p, 2, 2, v) != 2) { Serial.println("read: no answer"); return -1; }
  int pos = v[0] | (v[1] << 8);
  Serial.print("position: "); Serial.println(pos);
  return pos;
}

static void move(int delta) {
  int pos = readPosition();
  if (pos < 0) return;
  pos = constrain(pos + delta, 0, 4095);
  uint8_t p[3] = { 0x2A, (uint8_t)(pos & 0xFF), (uint8_t)(pos >> 8) };   // goal position
  uint8_t dummy[1];
  command(0x03, p, 3, 0, dummy);
  Serial.print("moving to "); Serial.println(pos);
}

void setup() {
  Serial.begin(115200);
  while (!Serial) {}
  busBegin();
  Serial.println("Servo bus test. p = ping, r = read position, + / - = move a little");
}

void loop() {
  if (!Serial.available()) return;
  switch (Serial.read()) {
    case 'p': ping(); break;
    case 'r': readPosition(); break;
    case '+': move(+100); break;
    case '-': move(-100); break;
  }
}
