#include "ServoBus.h"

static NRF_UARTE_Type* const UART_BUS = NRF_UARTE1;

void ServoBus::begin(int txPin, int rxPin, unsigned long baud) {
  digitalWrite(txPin, HIGH);                        // idle: sink off, bus released
  pinMode(txPin, OUTPUT);
  UART_BUS->ENABLE = UARTE_ENABLE_ENABLE_Disabled;
  UART_BUS->PSEL.TXD = digitalPinToPinName(txPin);
  UART_BUS->PSEL.RXD = digitalPinToPinName(rxPin);
  UART_BUS->PSEL.RTS = 0xFFFFFFFF;
  UART_BUS->PSEL.CTS = 0xFFFFFFFF;
  UART_BUS->BAUDRATE = (uint32_t)((((uint64_t)baud << 32) / 16000000ULL + 0x800) & 0xFFFFF000ULL);
  UART_BUS->CONFIG = 0;
  UART_BUS->ENABLE = UARTE_ENABLE_ENABLE_Enabled;
}

// Sends one frame and collects everything on the bus until txLen + replyLen bytes have arrived
// or timeoutMs has passed. The result is in _rx (our own echo first). Returns the byte count.
int ServoBus::transfer(const uint8_t* tx, int txLen, int replyLen, uint32_t timeoutMs) {
  memcpy(_tx, tx, txLen);
  UART_BUS->EVENTS_ENDRX = 0;
  UART_BUS->EVENTS_RXTO = 0;
  UART_BUS->RXD.PTR = (uint32_t)_rx;
  UART_BUS->RXD.MAXCNT = txLen + replyLen;
  UART_BUS->TXD.PTR = (uint32_t)_tx;
  UART_BUS->TXD.MAXCNT = txLen;
  UART_BUS->TASKS_STARTRX = 1;
  UART_BUS->TASKS_STARTTX = 1;

  uint32_t t0 = millis();
  while (!UART_BUS->EVENTS_ENDRX && millis() - t0 < timeoutMs) {}
  if (!UART_BUS->EVENTS_ENDRX) {                    // timeout: stop the receiver cleanly
    UART_BUS->TASKS_STOPRX = 1;
    while (!UART_BUS->EVENTS_RXTO) {}
    while (!UART_BUS->EVENTS_ENDRX) {}
  }
  UART_BUS->TASKS_STOPTX = 1;
  return UART_BUS->RXD.AMOUNT;
}

// Request: FF FF ID LEN INSTR PARAM... CHK, with CHK = ~(ID + LEN + INSTR + PARAMs).
// Reply:   FF FF ID LEN ERR PARAM... CHK. Returns the number of reply parameters or -1.
int ServoBus::command(uint8_t id, uint8_t instr, const uint8_t* params, int n, int replyParams, uint8_t* reply) {
  uint8_t tx[32];
  tx[0] = 0xFF; tx[1] = 0xFF; tx[2] = id; tx[3] = n + 2; tx[4] = instr;
  uint8_t sum = id + tx[3] + instr;
  for (int i = 0; i < n; i++) { tx[5 + i] = params[i]; sum += params[i]; }
  tx[5 + n] = ~sum;
  const int txLen = 6 + n;

  int got = transfer(tx, txLen, 6 + replyParams, 20);
  if (got < txLen + 6 || memcmp(_rx, tx, txLen) != 0) return -1;

  const uint8_t* r = _rx + txLen;                   // skip our own echo
  sum = r[2] + r[3] + r[4];
  for (int i = 0; i < replyParams; i++) { reply[i] = r[5 + i]; sum += r[5 + i]; }
  if (r[0] != 0xFF || r[1] != 0xFF || r[2] != id || (uint8_t)~sum != r[5 + replyParams]) return -1;
  return replyParams;
}

bool ServoBus::ping(uint8_t id) {
  uint8_t none[1];
  return command(id, 0x01, nullptr, 0, 0, none) == 0;
}

int ServoBus::readPosition(uint8_t id) {
  const uint8_t p[2] = { 0x38, 2 };                 // present position, 2 bytes
  uint8_t v[2];
  if (command(id, 0x02, p, 2, 2, v) != 2) return -1;
  return v[0] | (v[1] << 8);
}

bool ServoBus::setPosition(uint8_t id, uint16_t pos) {
  const uint8_t p[3] = { 0x2A, (uint8_t)(pos & 0xFF), (uint8_t)(pos >> 8) };   // goal position
  uint8_t none[1];
  return command(id, 0x03, p, 3, 0, none) == 0;     // the servo answers a write with a status packet
}
