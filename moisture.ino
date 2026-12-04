// Reads the moisture value from the sensor, returns it as a percentage
int readMoisture() {
  long total = 0;
  // Takes ten moisture readings (just for more accuracy)
  for (int i = 0; i < 10; i++) {
    total += analogReadMilliVolts(A0);
  }

  total /= 10; // Averages the readings

  total = map(total, DRY_MV, WET_MV, 0, 100); // Converts the voltage into a percentage

  total = constrain(total, 0, 100); // Forces to be in between 0 and 100%

  return total;
}

// Determines if the moisture percentage is acceptable depending on the plants specified stats
String moistureComparison(int moisturePercentage, int low, int high) {
  String status;
  // Compares based on inputed values
  if (moisturePercentage > high) {
    status = "Too much water";
  }
  else if (moisturePercentage < low) {
    status = "Needs more water";
  }
  else {
    status = "Perfect :)";
  }

  return status;
}