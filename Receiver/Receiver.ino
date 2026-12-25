#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

const int ldrPin = 2;
const int threshold = 350;
const unsigned long endOfMessage = 2500;  // ms of darkness; must be longer than the 2000 ms gap between words

bool lastState = false;
unsigned long stateChangeTime = 0;
unsigned long duration = 0;
unsigned long lastChange = 0;

String morseCode = "";
bool decodedShown = false;
bool bootDone = false;

// OLED
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

#define SDA_PIN 21
#define SCL_PIN 22

void typeWriterText(String msg, int delayTime = 80) {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  int16_t x1, y1;
  uint16_t w, h;
  display.getTextBounds(msg, 0, 0, &x1, &y1, &w, &h);
  int x = (SCREEN_WIDTH - w) / 2;
  int y = (SCREEN_HEIGHT - h) / 2;
  for (int i = 1; i <= msg.length(); i++) {
    display.clearDisplay();
    display.setCursor(x, y);
    display.print(msg.substring(0, i));
    display.display();
    delay(delayTime);
  }
}

void bootLineAnimation() {
  int startX = 10;
  int endX = SCREEN_WIDTH - 10;
  int y = SCREEN_HEIGHT - 10;

  for (int x = startX; x <= endX; x += 3) {
    display.drawLine(startX, y, x, y, SSD1306_WHITE);
    display.display();
    delay(10);
  }
}

void showReadyScreen() {
  display.clearDisplay();
  typeWriterText("Shishir's LIFI");
  delay(300);
  typeWriterText("Shishir's LIFI Ready!");
  delay(200);
  bootLineAnimation();
}

void showDecodedMessage(String msg) {
  display.clearDisplay();

  int textSize = 1;
  if (msg.length() <= 6) textSize = 3;
  else if (msg.length() <= 10) textSize = 2;
  else textSize = 1;

  display.setTextSize(textSize);
  display.setTextColor(SSD1306_WHITE);

  int16_t x1, y1;
  uint16_t w, h;
  display.getTextBounds(msg, 0, 0, &x1, &y1, &w, &h);
  int x = (SCREEN_WIDTH - w) / 2;
  int y = (SCREEN_HEIGHT - h) / 2;

  for (int i = 0; i <= 10; i++) {
    display.clearDisplay();
    display.setCursor(x, y - i);  // bounce effect
    display.println(msg);
    display.display();
    delay(30);
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(ldrPin, INPUT);
  Wire.begin(SDA_PIN, SCL_PIN);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C, OLED_RESET)) {
    Serial.println(F("SSD1306 allocation failed"));
    while (true);
  }

  showReadyScreen();  // Show only once at boot
  bootDone = true;
}

void loop() {
  int ldrValue = analogRead(ldrPin);
  bool lightON = ldrValue > threshold;
  unsigned long now = millis();

  if (lightON != lastState) {
    duration = now - stateChangeTime;
    stateChangeTime = now;

    if (lastState) {
      if (duration < 400) morseCode += ".";
      else morseCode += "-";
    } else {
      if (duration >= 1000) morseCode += "/";
      else if (duration >= 500) morseCode += "|";
    }

    lastState = lightON;
    lastChange = now;
  }

  if (!lightON && (now - lastChange > endOfMessage) && morseCode.length() > 0) {
    String decoded = decodeMorse(morseCode);
    Serial.println("Decoded: " + decoded);
    showDecodedMessage(decoded);
    morseCode = "";
    decodedShown = true;
  }
}

String decodeMorse(String code) {
  String decoded = "", currentSymbol = "";

  for (int i = 0; i < code.length(); i++) {
    char c = code[i];

    if (c == '.' || c == '-') currentSymbol += c;
    else {
      // The dark time before a message also adds a gap, so skip empty symbols
      if (currentSymbol.length() > 0) decoded += morseToChar(currentSymbol);
      if (c == '/' && decoded.length() > 0) decoded += " ";
      currentSymbol = "";
    }
  }
  if (currentSymbol.length() > 0) decoded += morseToChar(currentSymbol);
  return decoded;
}

char morseToChar(String code) {
  if (code == ".-") return 'A';
  if (code == "-...") return 'B';
  if (code == "-.-.") return 'C';
  if (code == "-..") return 'D';
  if (code == ".") return 'E';
  if (code == "..-.") return 'F';
  if (code == "--.") return 'G';
  if (code == "....") return 'H';
  if (code == "..") return 'I';
  if (code == ".---") return 'J';
  if (code == "-.-") return 'K';
  if (code == ".-..") return 'L';
  if (code == "--") return 'M';
  if (code == "-.") return 'N';
  if (code == "---") return 'O';
  if (code == ".--.") return 'P';
  if (code == "--.-") return 'Q';
  if (code == ".-.") return 'R';
  if (code == "...") return 'S';
  if (code == "-") return 'T';
  if (code == "..-") return 'U';
  if (code == "...-") return 'V';
  if (code == ".--") return 'W';
  if (code == "-..-") return 'X';
  if (code == "-.--") return 'Y';
  if (code == "--..") return 'Z';
  if (code == "-----") return '0';
  if (code == ".----") return '1';
  if (code == "..---") return '2';
  if (code == "...--") return '3';
  if (code == "....-") return '4';
  if (code == ".....") return '5';
  if (code == "-....") return '6';
  if (code == "--...") return '7';
  if (code == "---..") return '8';
  if (code == "----.") return '9';
  return '>';
}
