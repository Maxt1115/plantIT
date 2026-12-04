// Uses preferences to save plant info to memory
// Takes the values from the arrays and assigns them to keys
// Strictly just key assigning, the actual data is added in addPlants()
void savePlants() {
  prefs.begin("plantIT", false); // Loads in the plantIT namespace, allows read and write
  prefs.putInt("count", savedCount);
  prefs.putInt("current", currentIndex);

  for (int i = 0; i < savedCount; i++) {
    // Concats all the key names
    String keyName = "name" + String(i);
    String keyLow = "low" + String(i);
    String keyHigh = "high" + String(i);
    String keyCommon = "common" + String(i);

    // Assigns the key names to their respective values in the arrays
    prefs.putString(keyName.c_str(), savedNames[i]);
    prefs.putInt(keyLow.c_str(), savedLow[i]);
    prefs.putInt(keyHigh.c_str(), savedHigh[i]);
    prefs.putString(keyCommon.c_str(), savedCommon[i]);
  }
  prefs.end(); // Closes the namespace
}

// Uses preferences to load the plant info
// Sets the active variables for the current plant to its saved data
// If work -> returns true - Else or empty list -> returns false
bool loadPlants() {
  prefs.begin("plantIT", true); // Loads the plantIT namespace, allows read only

  savedCount = prefs.getInt("count", 0);

  // Makes sure the saved count is not greater than the max amount of plants
  // This should never happen.
  if (savedCount > maxPlants) {
    savedCount = maxPlants;
  }

  // If nothing is saved, closes storage and returns false
  if (savedCount == 0) {
    prefs.end();
    return false;
  }

  for (int i = 0; i < savedCount; i++) {
    // Concats all the key names
    String keyName = "name" + String(i);
    String keyLow = "low" + String(i);
    String keyHigh = "high" + String(i);
    String keyCommon = "common" + String(i);


    // Loads the keys into the arrays
    savedNames[i] = prefs.getString(keyName.c_str(), "");
    savedLow[i] = prefs.getInt(keyLow.c_str(), 0);
    savedHigh[i] = prefs.getInt(keyHigh.c_str(), 0);
    savedCommon[i] = prefs.getString(keyCommon.c_str(), "");
  }

  currentIndex = prefs.getInt("current", 0); // Loads the current index

  // This case would cause bugs, but shouldnt ever happen
  if (currentIndex >= savedCount) {
    currentIndex = 0;
  }

  prefs.end(); // Closes the namespace

  // Copies the current plant data into the active variables
  plantName = savedNames[currentIndex];
  lowMoist = savedLow[currentIndex];
  highMoist = savedHigh[currentIndex];
  plantCommon = savedCommon[currentIndex];

  return true; // Everything worked, yay!
}

// Puts the newly identified plant (plantName, lowMoist, highMoist) into the saved list
// Makes it the active plant, then saves the list to storage
void addPlants() {
  // Loops through all of the saved plants
  for (int i = 0; i < savedCount; i++) {
    // If the current plant is in the list -> makes sure not to add a duplicate
    if (savedNames[i].equalsIgnoreCase(plantName)) {
      // Refresh its values, incase they changed, unlikely
      savedLow[i] = lowMoist;
      savedHigh[i] = highMoist;
      savedCommon[i] = plantCommon;

      currentIndex = i; // Make the currentIndex that of the active plant

      savePlants(); // Resaves it
      return; // Stops so it doesnt get readded later by accident
    }
  }

  // It is a new plant, so it will get properly stored
  if (savedCount < maxPlants) { // If list is not full
    // Appends plants values to the end of the list
    savedLow[savedCount] = lowMoist;
    savedHigh[savedCount] = highMoist;
    savedNames[savedCount] = plantName;
    savedCommon[savedCount] = plantCommon;

    currentIndex = savedCount; // Sets it as active plant
    savedCount += 1; // Increases amount of saved plants by 1
  }
  else { // If list is full
    // Overwrites the current plant slot with the new one
    savedLow[currentIndex] = lowMoist;
    savedHigh[currentIndex] = highMoist;
    savedNames[currentIndex] = plantName;
    savedCommon[currentIndex] = plantCommon;
  }

  savePlants(); // Saves the updated list
}