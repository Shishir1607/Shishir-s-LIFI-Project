#define RECEIVER_PIN 34
#define THRESHOLD 2500     // Calibrate based on ambient light
#define SAMPLING_TIME 20   // Must match transmitter
#define BIT_COUNT 8

void setup() {
  Serial.begin(9600);
  pinMode(RECEIVER_PIN, INPUT);
  Serial.println("Receiver ready...");
}

void loop() {
  int sensorValue = analogRead(RECEIVER_PIN);

  // Start bit detected: LOW = LED OFF = sensor < threshold
  if (sensorValue < THRESHOLD) {
    delay(SAMPLING_TIME);  // Center on first data bit

    byte receivedByte = 0;

    for (int i = 0; i < BIT_COUNT; i++) {
      int val = analogRead(RECEIVER_PIN);
      bool bit = (val > THRESHOLD);  // LED ON = HIGH bit
      receivedByte |= (bit << i);    // LSB first
      delay(SAMPLING_TIME);
    }

    // Stop bit (optional pause)
    delay(SAMPLING_TIME);

    // Output the received character
    Serial.print((char)receivedByte);
  }
}