// Takes in body (String), Array of plant names (String), Array of scores (floats), loop max (int), Commons array (String)
// Returns amount of times looped, Fills in plant names (String), List of scores (floats), List of common names (Strings)
int parseBody(String body, String names[], float scores[], int maxCount, String commons[]) {
  JsonDocument doc; // Stores data
  DeserializationError err = deserializeJson(doc, body); // Reads data, fills into doc

  // True if parsing failed, stops code
  if (err) { 
    Serial.println(err.c_str());
    return 0;
  }

  int count = 0; // Times looped

  // Loops through the plants that Pl@ntNET chose
  for (int i = 0; i < doc["results"].size() && i < maxCount; i++) {
    // Adds to the list, the name of the plant and its confidence score
    names[i] = doc["results"][i]["species"]["scientificNameWithoutAuthor"].as<String>();
    scores[i] = doc["results"][i]["score"].as<float>();

    // Prints out the plant names and their confidence scores
    Serial.printf("%s (%s): %.2f\n", names[i].c_str(),
    doc["results"][i]["species"]["commonNames"][0].as<String>().c_str(), scores[i]);

    // Stores the common names for the plant options
    if (doc["results"][i]["species"]["commonNames"][0].isNull()) {
      commons[i] = "";
    }
    else {
      commons[i] = doc["results"][i]["species"]["commonNames"][0].as<String>();
    }

    count++;
  }

  Serial.println("Organ: " + doc["predictedOrgans"][0]["organ"].as<String>()); // Part of plant
  Serial.println("Requests left today: " + String(doc["remainingIdentificationRequests"].as<int>())); // Amount of calls for API left that day

  return count; // Amount of times looped
}