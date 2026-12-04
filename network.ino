// Tries to connect to CaseRegistered - returns (boolean) true if it connects <20s - false if not
bool wifiConnect() { 
  WiFi.mode(WIFI_STA); // Primes board to connect to WiFi
  WiFi.begin("CaseRegistered");  // Starts connecting to WiFi

  Serial.print("Connecting");
  int tries = 0;

  // Checks wifi status every .5 sec to see if connected - if 20 secs pass and no connection, breaks loop.
  while (WiFi.status() != WL_CONNECTED && tries < 40) {
    delay(500);
    Serial.print(".");
    tries++;
  }

  // if connected, good -> return true
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nConnected!");
    WiFi.setSleep(false); // Keeps WiFi from power-saving, which can interfere with the camera
    return true;
  } 
  // if not connected, bad -> return false
  else {
    Serial.println("\nFailed to connect.");
    return false;
  }
}

// Takes in photos, sizes, number of photos, packages them, sends them to Pl@ntNET -> returns body (String). If fail -> returns ""
String sendPhotos(uint8_t* photos[], size_t sizes[], int numPhotos) {
  String url = String("https://my-api.plantnet.org/v2/identify/all?api-key=") + netKey + String("&no-reject=true&nb-results=3&lang=en"); // url + API key + Return settings, gives access to AI

  String boundary = "youShallNotPass"; // Used to mark where the photo data stops and starts

  // Header text tells Pl@ntNET the field is "images" and the file is a JPEG - all stuff below is just syntax slop
  String head = String("--") + boundary + "\r\n";
  head += "Content-Disposition: form-data; name=\"images\"; filename=\"plant.jpg\"\r\n";
  head += "Content-Type: image/jpeg\r\n";
  head += "\r\n";

  String tail = String("--") + boundary + "--\r\n"; // This is the closing text for the photo data. Marks where to stop taking data

  size_t total = tail.length(); // Starts total size, tail only appears once

  // Loops through each photos data to find total
  for (int i = 0; i < numPhotos; i++) {
    total += head.length() + sizes[i] + 2;
  }

  size_t offset = 0; // Next free spot in the block - just a counting variable
  
  uint8_t* block = (uint8_t*)ps_malloc(total); // Specific container for holding the data package

  // If there wasnt enough memory for the package
  if (!block) {
    Serial.println("There is an error in the block");
    return "";
  }

  for (int i = 0; i < numPhotos; i++) {
    memcpy(block + offset, head.c_str(), head.length()); // This photo's label
    offset += head.length();

    memcpy(block + offset, photos[i], sizes[i]); // This photo's bytes
    offset += sizes[i];

    memcpy(block + offset, "\r\n", 2); // Line break after the photo
    offset += 2;
  }

  memcpy(block + offset, tail.c_str(), tail.length()); // Closing, once at the very end

  WiFiClientSecure clientW; // Establishes web encryption and connection
  HTTPClient clientH; // Communicates with the web

  clientW.setInsecure(); // Skip certificate check

  // Starts connection - tells Pl@ntNET the format/boundary - waits up to 15s for a reply
  clientH.begin(clientW, url); 
  clientH.addHeader(String("Content-Type"), "multipart/form-data; boundary=" + boundary);
  clientH.setTimeout(30000);

  int status = clientH.POST(block, total); // Sends the whole pacakage -> waits for reply (status) -> returns status code

  String body = clientH.getString(); // Copies the reply (data from picture)

  // Ends the connection, frees up memory
  clientH.end();
  free(block);

  // Makes sure we actually got data from the picturee + checks for ANY error response
  if (status != 200) {
    Serial.println("\nStatus error in sendPhotos: " + String(status));
    Serial.println(body);
    return "";
  }
  return body; // Returns the body as a String
}