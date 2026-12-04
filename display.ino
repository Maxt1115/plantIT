// Writes onto the screen
void displayStatus(String name, int moisture, String status, int low, int high, int pos, int totalPos) {
  const int barX = 4;
  const int barY = 46;
  const int barW = 120;
  const int barH = 8;
  bool blinkOn = (millis() / 500) % 2 == 0;
  String posText = String(pos) + "/" + String(totalPos);

  screen.clearBuffer();
  screen.setFont(u8g2_font_6x10_tr);

  int textW = screen.getStrWidth(name.c_str());
  
  int nameX = 0;

  if (textW > 128) {
    nameX = 128 - (millis() / 30) % (textW + 128);
  }

  screen.setCursor(nameX, 10);
  screen.print(name);

  screen.setCursor(128 - screen.getStrWidth(posText.c_str()), 22);
  screen.print(posText);

  screen.setCursor(0, 22);
  screen.print("Moisture: ");
  screen.print(moisture);
  screen.print("%");

  if (status != "Needs more water" || blinkOn) {
    screen.setCursor(0, 34);
    screen.print(status);
  }
  
  int fillW = moisture * barW / 100;
  int lowX = barX + low * barW / 100;
  int highX = barX + high * barW / 100;

  screen.drawFrame(barX, barY, barW, barH);
  screen.drawBox(barX, barY, fillW, barH);
  
  screen.setDrawColor(2);

  screen.drawLine(lowX, barY - 3, lowX, barY + barH + 2);
  screen.drawLine(highX, barY - 3, highX, barY + barH + 2);

  screen.setDrawColor(1);

  screen.sendBuffer();
}

// Displays 2 lines of text on the screen, pass "" for nothing
void showMessage(String line1, String line2) {
  screen.clearBuffer();
  screen.setFont(u8g2_font_6x10_tr);

  screen.setCursor(0, 26);
  screen.print(line1);

  screen.setCursor(0, 38);
  screen.print(line2);

  screen.sendBuffer();
}