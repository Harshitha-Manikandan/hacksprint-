#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define OLED_ADDR 0x3C

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

struct MedicineRecord {
  const char* id;
  const char* name;
  const char* info;
};

MedicineRecord records[] = {
  {"MED001", "Demo Product A", "Sample information"},
  {"MED002", "Demo Product B", "Sample information"},
  {"MED003", "Demo Product C", "Sample information"}
};
const int recordCount = sizeof(records) / sizeof(records[0]);

void showScreen(String line1, String line2 = "") {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("MEDIFY SMART KIOSK");
  display.println("--------------------");
  display.println(line1);
  if (line2.length()) display.println(line2);
  display.display();
}

void lookupID(String id) {
  id.trim();
  Serial.print("Received ID: ");
  Serial.println(id);

  if (id.length() == 0) {
    showScreen("No ID received", "Please try again");
    return;
  }

  for (int i = 0; i < recordCount; i++) {
    if (id.equalsIgnoreCase(records[i].id)) {
      Serial.println("Status: MATCH FOUND");
      Serial.print("Name: ");
      Serial.println(records[i].name);
      Serial.print("Details: ");
      Serial.println(records[i].info);
      showScreen("MATCH FOUND", records[i].name);
      delay(1500);
      showScreen(records[i].info, "ID: " + id);
      return;
    }
  }

  Serial.println("Status: NOT FOUND");
  showScreen("Medicine not found", "Check scanned ID");
}

void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22);

  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    Serial.println("OLED initialization failed. Check wiring.");
    while (true) delay(100);
  }

  showScreen("Ready to scan", "Enter ID in Serial");
  Serial.println("MEDIFY SMART KIOSK SIMULATION");
  Serial.println("Enter: MED001, MED002, MED003");
  Serial.println("Serial input represents barcode scanner output.");
}

void loop() {
  if (Serial.available()) {
    String scannedID = Serial.readStringUntil('\n');
    lookupID(scannedID);
    delay(1000);
    showScreen("Ready to scan", "Enter ID in Serial");
  }
}
