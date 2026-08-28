#define RX_PIN 34
#define THRESHOLD 600
#define BIT_DELAY 500

bool readBit() {
  int val = analogRead(RX_PIN);
  return (val > THRESHOLD);
}

void waitForStart() {
  Serial.println("Waiting for 3s HIGH start...");
  while (true) {
    if (readBit()) {
      unsigned long start = millis();
      while (readBit()) {
        if (millis() - start >= 3000) {
          Serial.println("START detected.");
          return;
        }
      }
    }
  }
}

char receiveByte() {
  char data = 0;
  Serial.print("Bits: ");
  for (int i = 0; i < 8; i++) {
    delay(BIT_DELAY);
    bool bitVal = readBit();
    data |= (bitVal << i);
    Serial.print(bitVal ? '1' : '0');
  }
  Serial.println();
  return data;
}

void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println("Receiver ready.");
}

void loop() {
  waitForStart();
  
  Serial.println("\n--- Receiving ---");  // FIXED: "\n" not "\\n"
  String received = "";

  for (int i = 0; i < 50; i++) {
    char c = receiveByte();
    if (c == '\n') {  // FIXED: '\n' not '\\n'
      break;
    }
    received += c;
    Serial.print("Char: '");
    Serial.print(c);
    Serial.println("'");
  }

  Serial.print("Received: '");
  Serial.print(received);
  Serial.println("'");
  Serial.println("--- Done ---\n");  // FIXED

  delay(2000);
}
