// Glove-side ESP32: reads all 5 pots, sends raw values over UART

// ---- Pot pins (analog)
const int thumbPotPin  = 34;
const int indexPotPin  = 35;
const int middlePotPin = 32;
const int ringPotPin   = 33;
const int pinkyPotPin  = 25;

void setup() {
  Serial.begin(115200);           //  debug
  Serial2.begin(115200, SERIAL_8N1, 16, 17); // UART to hand ESP32 
}

void loop() {
  int thumbRaw  = analogRead(thumbPotPin);
  int indexRaw  = analogRead(indexPotPin);
  int middleRaw = analogRead(middlePotPin);
  int ringRaw   = analogRead(ringPotPin);
  int pinkyRaw  = analogRead(pinkyPotPin);

  // Send as comma-separated line: thumb,index,middle,ring,pinky
  Serial2.print(thumbRaw);  Serial2.print(",");
  Serial2.print(indexRaw);  Serial2.print(",");
  Serial2.print(middleRaw); Serial2.print(",");
  Serial2.print(ringRaw);   Serial2.print(",");
  Serial2.println(pinkyRaw);

  delay(20);
}
