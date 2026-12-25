
#include <Arduino.h>
#include <SD.h>

File testFile;

void setup() {
  Serial.begin(115200);

  uint32_t start = millis();
  while (!Serial && millis() - start < 3000) {}

  Serial.println("\nTeensy 4.1 SD Card Test");

  if (!SD.begin(BUILTIN_SDCARD)) {
    Serial.println("ERROR: SD card initialization failed!");
    return;
  }

  Serial.println("SD card detected!");

  testFile = SD.open("TEENSY.TXT", FILE_WRITE);

  if (!testFile) {
    Serial.println("ERROR: Could not create/open file.");
    return;
  }

  testFile.println("Teensy 4.1 SD card test successful!");
  testFile.flush();
  testFile.close();

  Serial.println("Data written successfully!");

  testFile = SD.open("TEENSY.TXT", FILE_READ);

  if (!testFile) {
    Serial.println("ERROR: Could not read file.");
    return;
  }

  Serial.println("\nReading file contents:");

  while (testFile.available()) {
    Serial.write(testFile.read());
  }

  testFile.close();

  Serial.println("\n\nSD CARD TEST PASSED!");
}

void loop() {
}