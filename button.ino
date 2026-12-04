// Checks the button status
// Counts how long the button was pressed for and determines the type of press
// Time > 1000ms -> long press -> identify new plant
// Time < 1000ms -> short press -> changes the current plant
void handleButton() {
  bool pressed = digitalRead(D1) == LOW;

  // Gets the time for when the button is initially pressed
  if (pressed && !wasPressed) {
    pressStart = millis();
  }

  // Checks for if the button was released
  if (!pressed && wasPressed) {
    unsigned long held = millis() - pressStart; // Calcs time button was held down for
    // Checks for short press -> change the current plant
    if (held >= 50 && held <= 1000 && savedCount > 0) {
      currentIndex = (currentIndex + 1) % savedCount; // Changes to next plant
      // Sets active data to new plants data
      plantName = savedNames[currentIndex];
      lowMoist = savedLow[currentIndex];
      highMoist = savedHigh[currentIndex];
      plantCommon = savedCommon[currentIndex];

      lastCheck = 0; // Moisture needs to be checked again
      savePlants(); // Save the plant data
    }
    // Checks for long press -> identify new plant
    else if(held > 1000) {
      // Displayes identifying... on the screen
      showMessage("Identifying...", "");

      // If the plant gets identified -> add it to the list
      if (identifyPlant()) {
        addPlants();
        plantReady = true;
        lastCheck = 0;
      }
      // If identificatio failed, alerts to the screen
      else {
        showMessage("Could not Identify", "");
        delay(3000);
      }
    }
  }

  wasPressed = pressed; // Remembers the current button state for next time
}