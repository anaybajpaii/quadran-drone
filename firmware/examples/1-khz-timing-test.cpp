
#include <Arduino.h>

constexpr uint32_t LOOP_PERIOD_US = 1000;

uint32_t nextLoop;
uint32_t lastLoop;

uint32_t loopCount = 0;
uint32_t missedDeadlines = 0;

uint32_t minPeriod = UINT32_MAX;
uint32_t maxPeriod = 0;
uint64_t totalPeriod = 0;

int32_t maxJitter = 0;

void setup() {
  Serial.begin(115200);

  uint32_t start = millis();
  while (!Serial && millis() - start < 3000) {}

  uint32_t now = micros();

  nextLoop = now + LOOP_PERIOD_US;
  lastLoop = now;
}

void loop() {
  uint32_t now = micros();

  if ((int32_t)(now - nextLoop) < 0) {
    return;
  }

  uint32_t actualTime = micros();

  uint32_t period = actualTime - lastLoop;
  lastLoop = actualTime;

  int32_t jitter =
    (int32_t)(actualTime - nextLoop);

  if (jitter > maxJitter) {
    maxJitter = jitter;
  }

  if (period < minPeriod) minPeriod = period;
  if (period > maxPeriod) maxPeriod = period;

  totalPeriod += period;
  loopCount++;

  nextLoop += LOOP_PERIOD_US;

  if ((int32_t)(actualTime - nextLoop) >= 0) {
    missedDeadlines++;
    nextLoop = actualTime + LOOP_PERIOD_US;
  }

  // Future flight-control code goes here.

  if (loopCount >= 1000) {

    float averagePeriod =
      (float)totalPeriod / loopCount;

    Serial.println("\n--- 1 kHz LOOP REPORT ---");

    Serial.print("Iterations: ");
    Serial.println(loopCount);

    Serial.print("Average period (us): ");
    Serial.println(averagePeriod, 2);

    Serial.print("Minimum period (us): ");
    Serial.println(minPeriod);

    Serial.print("Maximum period (us): ");
    Serial.println(maxPeriod);

    Serial.print("Maximum positive jitter (us): ");
    Serial.println(maxJitter);

    Serial.print("Missed deadlines: ");
    Serial.println(missedDeadlines);

    Serial.println("-------------------------");

    loopCount = 0;
    totalPeriod = 0;
    minPeriod = UINT32_MAX;
    maxPeriod = 0;
    maxJitter = 0;
    missedDeadlines = 0;
  }
}