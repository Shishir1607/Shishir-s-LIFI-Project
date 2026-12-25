// Li-Fi transmitter: type a message in the serial monitor and the LED flashes it as Morse code.

// LED Pin
const int ledPin = 12;

void setup() {
  // Start Serial communication
  Serial.begin(115200);

  // Initialize LED pin
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);

  Serial.println("Li-Fi transmitter ready. Type a message and press Enter.");
}

void loop() {
  // Check if there's serial input
  if (Serial.available()) {
    String inputWord = Serial.readStringUntil('\n');
    inputWord.trim(); // Remove trailing newline/spaces
    if (inputWord.length() > 0) {
      Serial.println("Sending: " + inputWord);
      sendMorse(inputWord);
    }
  }
}

void sendMorse(String text) {
  text.toUpperCase();
  for (int i = 0; i < text.length(); i++) {
    char c = text[i];
    if (c == ' ') {
      delay(1200); // Word gap
    } else {
      String morse = charToMorse(c);
      for (int j = 0; j < morse.length(); j++) {
        if (morse[j] == '.') {
          blinkDot();
        } else if (morse[j] == '-') {
          blinkDash();
        }
        delay(200); // Intra-char gap
      }
      delay(600); // Inter-character gap
    }
  }
}

void blinkDot() {
  digitalWrite(ledPin, HIGH);
  delay(200);
  digitalWrite(ledPin, LOW);
}

void blinkDash() {
  digitalWrite(ledPin, HIGH);
  delay(600);
  digitalWrite(ledPin, LOW);
}

String charToMorse(char c) {
  switch (c) {
    case 'A': return ".-";
    case 'B': return "-...";
    case 'C': return "-.-.";
    case 'D': return "-..";
    case 'E': return ".";
    case 'F': return "..-.";
    case 'G': return "--.";
    case 'H': return "....";
    case 'I': return "..";
    case 'J': return ".---";
    case 'K': return "-.-";
    case 'L': return ".-..";
    case 'M': return "--";
    case 'N': return "-.";
    case 'O': return "---";
    case 'P': return ".--.";
    case 'Q': return "--.-";
    case 'R': return ".-.";
    case 'S': return "...";
    case 'T': return "-";
    case 'U': return "..-";
    case 'V': return "...-";
    case 'W': return ".--";
    case 'X': return "-..-";
    case 'Y': return "-.--";
    case 'Z': return "--..";
    case '1': return ".----";
    case '2': return "..---";
    case '3': return "...--";
    case '4': return "....-";
    case '5': return ".....";
    case '6': return "-....";
    case '7': return "--...";
    case '8': return "---..";
    case '9': return "----.";
    case '0': return "-----";
    default: return "";
  }
}
