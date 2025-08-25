#define TRANSMIT_LED 5
#define SAMPLING_TIME 20  // ms per bit

char* text = " The Boys";

// Internal flags and counters
bool transmit_data = true;
int bytes_counter;
int total_bytes;

void setup() {
  pinMode(TRANSMIT_LED, OUTPUT);
  digitalWrite(TRANSMIT_LED, HIGH);  // Idle state (stop bit)
  total_bytes = strlen(text);
  bytes_counter = total_bytes;
  Serial.begin(9600);
  Serial.println("Transmitter readdy...");
}

void loop() {
  while (transmit_data) {
    transmit_byte(text[total_bytes - bytes_counter]);
    bytes_counter--;

    if (bytes_counter == 0) {
      transmit_data = false;
    }
    delay(100);  // Delay between characters
  }

  transmit_data = true;
  bytes_counter = total_bytes;
  delay(1000);  // Pause before retransmitting
}

void transmit_byte(char data_byte) {
  // Start bit (LOW)
  digitalWrite(TRANSMIT_LED, LOW);
  delay(SAMPLING_TIME);

  // Send 8 bits, LSB first
  for (int i = 0; i < 8; i++) {
    bool bitVal = (data_byte >> i) & 0x01;
    digitalWrite(TRANSMIT_LED, bitVal ? HIGH : LOW);
    delay(SAMPLING_TIME);
  }

  // Stop bit (HIGH)
  digitalWrite(TRANSMIT_LED, HIGH);
  delay(SAMPLING_TIME);
}
