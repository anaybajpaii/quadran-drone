
#include <Arduino.h>
#include <SD.h>
#include <IntervalTimer.h>

constexpr uint32_t LOOP_RATE_US = 1000;
constexpr uint16_t BUFFER_SIZE = 512;
constexpr uint16_t BUFFER_MASK = BUFFER_SIZE - 1;

struct LogRecord {
  uint32_t timestamp;
  uint32_t sequence;
};

LogRecord buffer[BUFFER_SIZE];

volatile uint16_t head = 0;
volatile uint16_t tail = 0;

volatile uint32_t droppedRecords = 0;
volatile uint32_t producedRecords = 0;

IntervalTimer timer;
File logFile;

uint32_t lastReport = 0;
uint32_t lastFlushCount = 0;
uint32_t totalWritten = 0;

bool loggingError = false;

void onTimer() {
  uint16_t next = (head + 1) & BUFFER_MASK;

  if (next == tail) {
    droppedRecords++;
    return;
  }

  buffer[head].timestamp = micros();
  buffer[head].sequence = producedRecords;

  asm volatile("" ::: "memory");

  head = next;
  producedRecords++;
}

void setup() {
  Serial.begin(115200);

  uint32_t start = millis();
  while (!Serial && millis() - start < 3000) {}

  Serial.println("\nBuffered SD Logger");

  if (!SD.begin(BUILTIN_SDCARD)) {
    Serial.println("ERROR: SD initialization failed!");
    loggingError = true;
    return;
  }

  Serial.println("SD card detected.");

  logFile = SD.open("LOG.BIN", FILE_WRITE);

  if (!logFile) {
    Serial.println("ERROR: Cannot open log file!");
    loggingError = true;
    return;
  }

  Serial.println("Log file opened.");

  if (!timer.begin(onTimer, LOOP_RATE_US)) {
    Serial.println("ERROR: Timer initialization failed!");
    logFile.close();
    loggingError = true;
    return;
  }

  Serial.println("1 kHz timer started.");

  lastReport = millis();
}

void loop() {
  if (!logFile || loggingError) {
    return;
  }

  uint16_t currentHead = head;

  asm volatile("" ::: "memory");

  uint16_t available =
    (currentHead - tail) & BUFFER_MASK;

  if (available > 0) {

    uint16_t contiguous = BUFFER_SIZE - tail;

    uint16_t count =
      available < contiguous ? available : contiguous;

    size_t bytesExpected = count * sizeof(LogRecord);

    size_t bytesWritten = logFile.write(
      (uint8_t*)&buffer[tail],
      bytesExpected
    );

    if (bytesWritten != bytesExpected) {
      loggingError = true;
      timer.end();
      Serial.println("ERROR: SD write failed!");
      return;
    }

    tail = (tail + count) & BUFFER_MASK;
    totalWritten += count;
  }

  if (totalWritten - lastFlushCount >= 1000) {
    logFile.flush();
    lastFlushCount = totalWritten;
  }

  if (millis() - lastReport >= 5000) {

    Serial.println("\n--- LOGGER REPORT ---");

    Serial.print("Records generated: ");
    Serial.println(producedRecords);

    Serial.print("Records written: ");
    Serial.println(totalWritten);

    Serial.print("Dropped records: ");
    Serial.println(droppedRecords);

    uint16_t occupancy =
      (head - tail) & BUFFER_MASK;

    Serial.print("Buffer occupancy: ");
    Serial.println(occupancy);

    Serial.println("---------------------");

    lastReport = millis();
  }
}