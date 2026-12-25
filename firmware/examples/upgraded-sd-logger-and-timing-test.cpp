
#include <Arduino.h>
#include <SD.h>
#include <IntervalTimer.h>

// --------------------------------
// CONFIGURATION
// --------------------------------

constexpr uint32_t PERIOD_US = 1000;
constexpr uint32_t REPORT_MS = 5000;

constexpr uint16_t BUFFER_SIZE = 512;
constexpr uint16_t BUFFER_MASK = BUFFER_SIZE - 1;

struct LogRecord {
  uint32_t timestamp;
  uint32_t sequence;
  uint32_t interval;
  int32_t jitter;
};

// --------------------------------
// GLOBALS
// --------------------------------

LogRecord buffer[BUFFER_SIZE];

volatile uint16_t head = 0;
volatile uint16_t tail = 0;

volatile uint32_t sequenceCounter = 0;
volatile uint32_t droppedRecords = 0;

volatile uint32_t minInterval = UINT32_MAX;
volatile uint32_t maxInterval = 0;
volatile uint32_t maxAbsJitter = 0;

volatile uint32_t intervalsOver1000 = 0;
volatile uint32_t intervalsOver1500 = 0;

uint32_t previousMicros = 0;

uint32_t totalWritten = 0;
uint32_t lastFlush = 0;
uint32_t lastReport = 0;

IntervalTimer timer;
File logFile;

bool loggingError = false;

// --------------------------------
// TIMER INTERRUPT
// --------------------------------

void onTimer() {

  uint32_t now = micros();

  uint32_t interval = now - previousMicros;
  previousMicros = now;

  int32_t jitter =
    (int32_t)interval - (int32_t)PERIOD_US;

  uint32_t absJitter =
    jitter < 0 ? (uint32_t)(-jitter) : (uint32_t)jitter;

  uint32_t sequence = sequenceCounter++;

  if (sequence > 0) {

    if (interval < minInterval)
      minInterval = interval;

    if (interval > maxInterval)
      maxInterval = interval;

    if (absJitter > maxAbsJitter)
      maxAbsJitter = absJitter;

    if (interval > 1000)
      intervalsOver1000++;

    if (interval > 1500)
      intervalsOver1500++;
  }

  uint16_t next = (head + 1) & BUFFER_MASK;

  if (next == tail) {
    droppedRecords++;
    return;
  }

  buffer[head].timestamp = now;
  buffer[head].sequence = sequence;
  buffer[head].interval = interval;
  buffer[head].jitter = jitter;

  asm volatile("" ::: "memory");

  head = next;
}

// --------------------------------
// SETUP
// --------------------------------

void setup() {

  Serial.begin(115200);

  uint32_t start = millis();

  while (!Serial && millis() - start < 3000) {}

  Serial.println("\n1 kHz SD Timing Test");

  if (!SD.begin(BUILTIN_SDCARD)) {
    Serial.println("ERROR: SD initialization failed");
    loggingError = true;
    return;
  }

  if (SD.exists("LOAD2.BIN")) {
    Serial.println("ERROR: LOAD2.BIN already exists.");
    Serial.println("Back it up and rename/delete it first.");
    loggingError = true;
    return;
  }

  logFile = SD.open("LOAD2.BIN", FILE_WRITE);

  if (!logFile) {
    Serial.println("ERROR: Cannot open LOAD2.BIN");
    loggingError = true;
    return;
  }

  Serial.println("SD card detected.");
  Serial.println("Log file opened.");

  previousMicros = micros();

  if (!timer.begin(onTimer, PERIOD_US)) {
    Serial.println("ERROR: Timer initialization failed");
    logFile.close();
    loggingError = true;
    return;
  }

  Serial.println("Timer started at 1 kHz.");

  lastReport = millis();
}

// --------------------------------
// MAIN LOOP
// --------------------------------

void loop() {

  if (loggingError)
    return;

  // Snapshot producer position.
  noInterrupts();
  uint16_t currentHead = head;
  interrupts();

  uint16_t available =
    (currentHead - tail) & BUFFER_MASK;

  // Write contiguous batches.
  if (available > 0) {

    uint16_t contiguous = BUFFER_SIZE - tail;

    uint16_t count =
      available < contiguous ? available : contiguous;

    size_t bytesExpected =
      count * sizeof(LogRecord);

    size_t bytesWritten = logFile.write(
      (uint8_t*)&buffer[tail],
      bytesExpected
    );

    if (bytesWritten != bytesExpected) {
      loggingError = true;
      timer.end();
      Serial.println("ERROR: SD write failed");
      return;
    }

    noInterrupts();
    tail = (tail + count) & BUFFER_MASK;
    interrupts();

    totalWritten += count;
  }

  // Flush every 1000 written records.
  if (totalWritten - lastFlush >= 1000) {

    logFile.flush();
    lastFlush = totalWritten;
  }

  // --------------------------------
  // REPORT EVERY 5 SECONDS
  // --------------------------------

  if (millis() - lastReport >= REPORT_MS) {

    noInterrupts();

    uint32_t ticks = sequenceCounter;
    uint32_t dropped = droppedRecords;

    uint32_t minI = minInterval;
    uint32_t maxI = maxInterval;
    uint32_t maxJ = maxAbsJitter;

    uint32_t over1000 = intervalsOver1000;
    uint32_t over1500 = intervalsOver1500;

    uint16_t currentH = head;
    uint16_t currentT = tail;

    // Reset window statistics.
    minInterval = UINT32_MAX;
    maxInterval = 0;
    maxAbsJitter = 0;

    intervalsOver1000 = 0;
    intervalsOver1500 = 0;

    interrupts();

    uint16_t occupancy =
      (currentH - currentT) & BUFFER_MASK;

    Serial.println("\n--- TIMING + SD REPORT ---");

    Serial.print("Timer ticks: ");
    Serial.println(ticks);

    Serial.print("Records written: ");
    Serial.println(totalWritten);

    Serial.print("Dropped records: ");
    Serial.println(dropped);

    Serial.print("Buffer occupancy: ");
    Serial.println(occupancy);

    Serial.print("Minimum interval (us): ");
    Serial.println(minI);

    Serial.print("Maximum interval (us): ");
    Serial.println(maxI);

    Serial.print("Maximum absolute jitter (us): ");
    Serial.println(maxJ);

    Serial.print("Intervals > 1000 us: ");
    Serial.println(over1000);

    Serial.print("Intervals > 1500 us: ");
    Serial.println(over1500);

    Serial.println("--------------------------");

    lastReport = millis();
  }
}