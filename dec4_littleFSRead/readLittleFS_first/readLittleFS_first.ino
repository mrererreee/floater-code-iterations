/* -------------- NECESSARY LIBRARIES ------------- */ 
#include <FS.h> // file system
#include <Wire.h>
#include <MS5837.h>
#include <LittleFS.h> // file system
#include <Preferences.h>

/* ----------- PIN SETUP ---------*/ 
#define RXD1 15
#define TXD1 16
#define STATE_PIN 17
#define STATE_LED 47
const int PHOTORESISTOR_PIN = 22;

/* ----------- PHOTORESISTOR CALCULATION CONSTANTS ------------- */ 
const float V_REF = 3.3;
const float R_BITS = 12.0;
const float ADC_STEPS = (1 << int(R_BITS)) - 1;
const int threshold = 2000;
int voltage;

/* ----------- INSTANTIATING OBJECTS -------------- */ 
HardwareSerial blueTooth(2);
Preferences prefs;
MS5837 sensor;

/* ------------- SETTING UP FILE IN LITTLEFS ------------ */
const char* LOG_PATH = "/samplelog.txt"; // file name to read

// dump file contents into txt file
void dumpFile(const char* path) {

  if(!LittleFS.exists(path)) {
    Serial.printf("File not found: %s\n", path);
    return;
  }
  
  File f = LittleFS.open(path, FILE_READ);
  if (!f) {
    Serial.println("Open failed");
    return;
  }

  Serial.printf("---%s (size: %d bytes) ---\n", path, (int)f.size());

  // stream out whole file
  while (f.available()) {
    Serial.write(f.read());
  }
  Serial.println("\n------------");
  f.close();

}

void listRoot() {
  File root = LittleFS.open("/");
  if(!root || !root.isDirectory()) {
    Serial.println("Root open failed");
    return;
  }
  Serial.println("Listing /");
  File file = root.openNextFile();
  if (!file) Serial.println("(empty)");
  while (file) {
    Serial.printf("  %s   (%d bytes)\n", file.name(), (int)file.size());
    file = root.openNextFile();
  }
}

void setup() {
  // start serial monitor
  Serial.begin(115200);

  // come-up time
  uint32_t tStart = millis();
  while (!Serial && (millis() - tStart < 2000)) {}

  Serial.println("\n=== LittleFS READER ===");

  if (!LittleFS.begin(false)) {
    Serial.println("LittleFS mount failed");
    while(1) {}
  }

  // get parameters
  size_t used = LittleFS.usedBytes();
  size_t total = LittleFS.totalBytes();
  Serial.printf("Mounted. Used %u / %u bytes\n\n", (unsigned)used, (unsigned)total);

  // show directory 
  listRoot();
  Serial.println();

  // print file contents
  dumpFile(LOG_PATH);

  Serial.println("\nDone. Press EN/RESET to reprint.");

}

void loop() {
  // put your main code here, to run repeatedly:

}
