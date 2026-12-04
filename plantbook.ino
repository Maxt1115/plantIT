// Looks up the plant on Open Plantbook -> fills in minMoist and maxMoist -> returns true if it worked
// The int& passes through the original variable, instead of creating a copy when passed through the function
// This is done so that we can essentially return 3 values instead of just the bool
bool getMoistureRange(String name, int& minMoist, int& maxMoist) {
  // Establishes name - turns to lowercase - replaces spaces with %20 so website registers. This is the code for space
  String pid = name;
  pid.toLowerCase();
  pid.replace(" ", "%20");

  String url = String("https://open.plantbook.io/api/v1/plant/detail/") + pid + String("/"); // Concats URL

  WiFiClientSecure clientW; // Establishes web encryption and connection
  HTTPClient clientH; // Communicates with the web

  clientW.setInsecure(); // Skip certificate check

  // Starts connection - Sends API token - waits up to 15s for a reply
  clientH.begin(clientW, url); 
  clientH.addHeader("Authorization", String("Token ") + plantBookKey);
  clientH.setTimeout(15000);

  int status = clientH.GET(); // status code - 200 means good
  String body = clientH.getString(); // body of reply

  clientH.end();

  // Get request worked -> continue - Get request had some error -> returns
  if (status != 200) { 
    Serial.println("\nStatus error in getMoistureRange: " + String(status));
    Serial.println(body);
    return false;
  }
  
  JsonDocument doc; // Stores data
  DeserializationError err = deserializeJson(doc, body); // Reads data, fills into doc

  if (err) { // True if parsing failed, stops code
    Serial.println(err.c_str());
    return false;
  }
  else if (doc["min_soil_moist"].isNull() || doc["max_soil_moist"].isNull()) { // If moisture value not found, stops code
    Serial.println("Moisture range not found");
    return false;
  }

  minMoist = doc["min_soil_moist"].as<int>(); // Min moist level (percentage)
  maxMoist = doc["max_soil_moist"].as<int>(); // Max moist level (percentage)

  return true; // All code ran, so true
}