#define TX_PIN 4          
#define BIT_DELAY 200    

void sendBit(bool bitVal) {
  digitalWrite(TX_PIN, bitVal ? HIGH : LOW);
  delay(BIT_DELAY);
}

void sendByte(char data) {
  for (int i = 0; i < 8; i++) {
    bool bitVal = (data >> i) & 0x01;
    sendBit(bitVal);
  }
}

void setup() {
  pinMode(TX_PIN, OUTPUT);
  digitalWrite(TX_PIN, LOW);  
  Serial.begin(115200);
  delay(500);
  Serial.println("Transmitter ready.");
  Serial.println("Type message + Enter:");
}

void loop() {
  if (Serial.available() > 0) {
    String msg = Serial.readStringUntil('\n');
    msg.trim();

    if (msg.length() == 0) return;

    Serial.print("Sending: '");
    Serial.print(msg);
    Serial.println("'");

    // 3s START pulse
    digitalWrite(TX_PIN, HIGH);
    delay(3000);

    // Send message bytes
    for (int i = 0; i < msg.length(); i++) {
      sendByte(msg[i]);
    }

    // Terminator
    sendByte('\n');

    digitalWrite(TX_PIN, LOW);
    Serial.println("Done. Ready for next.\n");
  }
}