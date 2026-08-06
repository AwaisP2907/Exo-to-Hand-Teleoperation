#include <ESP32Servo.h>

// ---- Servo pins ----
const int thumbServoPin  = 22; // reversed
const int indexServoPin  = 21; // reversed
const int middleServoPin = 19; // normal
const int ringServoPin   = 18; // normal
const int pinkyServoPin  = 5;  // normal

// ---- Calibrated + padded raw ranges (from glove pots) ----
// Full-fist open/close calibration sweeps. Ring and pinky trimmed
// from initial calibration to compensate for incomplete mechanical
// return-to-extension under load (see README).
const int thumbMin = 1350,  thumbMax = 2130;
const int indexMin = 940,   indexMax = 1800;
const int middleMin = 960,  middleMax = 1860;
const int ringMin = 950,    ringMax = 1650;   // trimmed from 1910
const int pinkyMin = 920,   pinkyMax = 1750;  // trimmed from 1950

Servo thumbServo, indexServo, middleServo, ringServo, pinkyServo;

void setup() {
  Serial.begin(115200);            // USB debug
  Serial2.begin(115200, SERIAL_8N1, 16, 17); // UART from glove ESP32 (RX=16, TX=17)

  thumbServo.attach(thumbServoPin);
  indexServo.attach(indexServoPin);
  middleServo.attach(middleServoPin);
  ringServo.attach(ringServoPin);
  pinkyServo.attach(pinkyServoPin);
}

void loop() {
  if (Serial2.available()) {
    String line = Serial2.readStringUntil('\n');

    int vals[5];
    int idx = 0;
    int start = 0;
    for (int i = 0; i <= line.length() && idx < 5; i++) {
      if (i == line.length() || line[i] == ',') {
        vals[idx] = line.substring(start, i).toInt();
        start = i + 1;
        idx++;
      }
    }

    if (idx == 5) {
      int thumbAngle  = constrain(map(vals[0], thumbMin, thumbMax, 180, 0), 0, 180);
      int indexAngle  = constrain(map(vals[1], indexMin, indexMax, 180, 0), 0, 180);
      int middleAngle = constrain(map(vals[2], middleMin, middleMax, 0, 180), 0, 180);
      int ringAngle   = constrain(map(vals[3], ringMin, ringMax, 0, 180), 0, 180);
      int pinkyAngle  = constrain(map(vals[4], pinkyMin, pinkyMax, 0, 180), 0, 180);

      thumbServo.write(thumbAngle);
      indexServo.write(indexAngle);
      middleServo.write(middleAngle);
      ringServo.write(ringAngle);
      pinkyServo.write(pinkyAngle);
    }
  }
}
