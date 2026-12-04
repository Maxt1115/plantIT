#include "API_keys.h"
#include <WiFi.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include <ArduinoJson.h>
#include "esp_camera.h"
#include <U8g2lib.h>
#include <Preferences.h>

#define PWDN_GPIO_NUM  -1
#define RESET_GPIO_NUM -1
#define XCLK_GPIO_NUM  10
#define SIOD_GPIO_NUM  40
#define SIOC_GPIO_NUM  39
#define Y9_GPIO_NUM    48
#define Y8_GPIO_NUM    11
#define Y7_GPIO_NUM    12
#define Y6_GPIO_NUM    14
#define Y5_GPIO_NUM    16
#define Y4_GPIO_NUM    18
#define Y3_GPIO_NUM    17
#define Y2_GPIO_NUM    15
#define VSYNC_GPIO_NUM 38
#define HREF_GPIO_NUM  47
#define PCLK_GPIO_NUM  13

// Creates the plant "class", name, minimum moisture level, maximum moisture level
struct Plant {
  const char* name; int minMoisture; int maxMoisture;
  };

// Array List of plants - manual additions
Plant plants[] = {
  {"Dracaena hyacinthoides", 10, 15}
};

const int plantCount = sizeof(plants) / sizeof(plants[0]); // Size of plants - Total amount of data / One point of data -> number of data points
const int numPhotos = 3; // Number of photos taken each time
const int DRY_MV = 2830; // No water
const int WET_MV = 1320; // All water
String plantName = ""; // The identified plant
String plantCommon = ""; // The common name for the chosen plant
int lowMoist = 0; // Its minimum moisture %
int highMoist = 0; // Its maximum moisture %
bool plantReady = false; // True once a plant has been identified with a range
U8G2_SSD1306_128X64_NONAME_F_HW_I2C screen(U8G2_R0, U8X8_PIN_NONE); // The screen
unsigned long lastCheck = 0; // When moisture was last read (in ms)
int currentMoisture = 0; // Latest moisture reading
String currentStatus = ""; // Latest status
Preferences prefs; // Lets the board remember things
const int maxPlants = 10; // Max number of plants allowed to be saved
String savedNames[maxPlants]; // Names of saved plants
int savedLow[maxPlants]; // Lower moisture bound for saved plants
int savedHigh[maxPlants]; // Upper moisture bound for saved plants
String savedCommon[maxPlants]; // Common names of saved plants
int savedCount = 0; // How many plants are saved
int currentIndex = 0; // Which one is active
bool wasPressed = false; // Tracks if button is pressed
unsigned long pressStart = 0; // Stores the moment at which the button is pressed

// Takes in String name from PlantNET -> finds in plants -> returns index - no finds in plants -> returns -1
int getIndex(String findPlant) {
  for (int i = 0; i < plantCount; i++) {
    if (findPlant.equalsIgnoreCase(plants[i].name)) {
      return i;
    }
  }
  return -1;
}

void setup() {
  Serial.begin(115200); // Connects the board to my computer
  delay(2000); // Time to init
  screen.begin(); // Starts the screen

  pinMode(D1, INPUT_PULLUP); // Sets the button up

  // Makes sure camera starts up correctly
  if (!cameraStart()) {
    Serial.println("Camera did not start correctly. You will not be able to identify new plants.");
  }
  // Tries to connect to wifi
  if (!wifiConnect()) {
    Serial.println("The Wifi was unable to connect");
  }

  if (loadPlants()) { // If plants are already saved
    Serial.println("Loaded saved plant: " + plantName);
    plantReady = true;
  }
  else { // If there is no plant set or identified
    Serial.println("No plant is currently set, hold the button to identify a new one.");
  }
}

void loop(){
  handleButton(); // Checks for button pressing
  
  // If plantReady is false: wait 30ms, then return
  if (!plantReady) {
    showMessage("Hold button to", "identify a plant");
    delay(30);
    return;
  }

  // Moisture sensor timer, every 5 seconds it updates
  if (millis() - lastCheck >= 5000) {
    currentMoisture = readMoisture(); // Reads the moisture percentage
    currentStatus = moistureComparison(currentMoisture, lowMoist, highMoist); // Gets plant status

    Serial.printf("%s is at %d%% moisture level and its status is: %s\n", plantName.c_str(), currentMoisture, currentStatus.c_str());
    Serial.println(analogReadMilliVolts(A0));
    lastCheck = millis();
  }

  String shownName = plantCommon.isEmpty() ? plantName : plantCommon; // If the common name is empty -> show the scientific name - else -> show common name

  displayStatus(shownName, currentMoisture, currentStatus, lowMoist, highMoist, currentIndex + 1, savedCount); // Puts current status on the screen

  delay(30); // Wait 30 ms
}
