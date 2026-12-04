// Uses numPhotos, identifies the plant, fills in plantName, lowMoist, highMoist
// If runs correctly -> Returns true, Otherwise -> Returns false
bool identifyPlant() {
  // Checks for wifi connection, if not doesnt attempt to identify the plants
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("Wifi not connected");
    return false;
  }

  uint8_t* photos[numPhotos];
  size_t sizes[numPhotos];
  String commons[3];
 
  // Test loop for taking pictures
  for (int i = 0; i < 3; i++) { 
    camera_fb_t* test = esp_camera_fb_get(); // Takes a picture to get cameras exposure good, before real picture
    if (test) {
      esp_camera_fb_return(test); // Gets rid of photo
    }
  }

  // Real loop for taking pictures
  for (int i = 0; i < numPhotos; i++) {
    showMessage("Taking photo: ", String(i + 1) + " of " + String(numPhotos)); // Display status
    camera_fb_t* plantPic = esp_camera_fb_get(); // Takes actual picture of the plant
    
    // Makes sure plant picture was taken correctly
    if (!plantPic) {
      Serial.println("The picture was not taken correctly");
      for (int j = 0; j < i; j++) { // Frees previous photos
        free(photos[j]);
      }
      return false;
    }

    size_t picSize = plantPic->len; // Gets size of plant picture
    Serial.printf("The photo is %u bytes\n", picSize);

    photos[i] = (uint8_t*) ps_malloc(picSize); // Reserves memory for the photo

    // Makes sure that photos[i] was set up correctly
    if (!photos[i]) {
      Serial.println("There is an error in storing the photo in the main loop");
      esp_camera_fb_return(plantPic); // Done with the photo -> give its memory back
      for (int j = 0; j < i; j++) { // Frees previous photos
        free(photos[j]);
      }
      return false;
    }

    memcpy(photos[i], plantPic->buf, picSize); // Copies the photo

    sizes[i] = picSize; // Copies the size of the photo
    esp_camera_fb_return(plantPic); // Done with the photo -> give its memory back

    if (i < numPhotos - 1) {
      Serial.println("Next picture in 1 second");
      delay(1000);
    }
  }

  showMessage("Asking Pl@ntNET", ""); // Display status
  String body = sendPhotos(photos, sizes, numPhotos); // Sends the photos, sizes, # of photos to Pl@ntNET -> gets the reply body
  
  // Free all the photos
  for (int i = 0; i < numPhotos; i++) {
    free(photos[i]);
  }

  // If Pl@ntNET returned nothing, throws error and stops
  if (body.isEmpty()) {
    Serial.println("Pl@ntNET did not return any information");
    return false;
  }

  String names[3]; // Potential plant names - to be filled in
  float scores[3]; // Their respective scores - to be filled in

  // Declaration!
  int chosen = -1;
  String source = "";

  int numGuesses = parseBody(body, names, scores, 3, commons);

  // Makes sure that Pl@ntNET found a plant
  if (numGuesses == 0) { 
    Serial.println("No plant name was found");
    return false;
  }

  showMessage("Looking up plant", "information"); // Display status

  // Loops through each guess, checking if its in the database or the table
  for (int i = 0; i < numGuesses; i++) {
    int index = getIndex(names[i]); // Gets index of plant if its in table, -1 if not

    // Only chooses guesses with high accuracy, ommits redundent guesses
    if (scores[i] < 0.10) {
      Serial.printf("\nThe remaining guesses have very low confidence scores, less than %.2f\n", scores[i]);
      break;
    }
    
    // Checks open plantbook first -> no match -> checks table
    if (getMoistureRange(names[i], lowMoist, highMoist)) {
      source = "Open PlantBook";
      chosen = i;
      break;
    }
    else if (index != -1) {
      lowMoist = plants[index].minMoisture;
      highMoist = plants[index].maxMoisture;
      source = "The table.";
      chosen = i;
      break;
    }
  }

  if (chosen != -1) { // Displays chosen plant plus additional info
    Serial.printf("\nGuess number: %d\nName: %s\nConfidence score: %.0f%%\n", (chosen + 1), names[chosen].c_str(), (scores[chosen] * 100));
    Serial.printf("\nMoisture range: %d -> %d%%\nSource: %s\n", lowMoist, highMoist, source.c_str());
    plantName = names[chosen]; // Save the plant for loop() to use
    plantCommon = commons[chosen]; // Save the common plant name
    return true; // Tell loop() it can start checking
  }
  else { // Displays if no guesses were found
    Serial.println("\nNone of the top guesses could find a moisture range\n");
    return false;
  }
}