#include <math.h>

// Auto Intensity Street Light
// Arduino UNO + LDR + White LED

const int LDR_PIN = A0;
const int LED_PIN = 9;

// LDR Sensor Parameters
const float GAMMA = 0.7;
const float RL10 = 50.0;

// Light intensity limit
const float MAX_LUX = 1000.0;

void setup() {
  Serial.begin(9600);

  pinMode(LED_PIN, OUTPUT);

  analogWrite(LED_PIN, 0);

  Serial.println("Auto Intensity Street Light Started");
}

void loop() {

  // Read LDR Sensor
  int analogValue = analogRead(LDR_PIN);

  // Convert analog value into voltage
  float voltage = analogValue * (5.0 / 1024.0);

  // Calculate LDR resistance
  float resistance = 0;

  if (voltage > 0.0 && voltage < 5.0) {
    resistance = 2000.0 * voltage / (5.0 - voltage);
  }

  // Calculate light intensity in Lux
  float lux = 0;

  if (resistance > 0) {
    lux = pow(
      RL10 * 1000.0 * pow(10.0, GAMMA) / resistance,
      1.0 / GAMMA
    );
  }

  // Control LED brightness
  int brightness = 0;

  if (lux < MAX_LUX) {
    brightness = (int)(
      255.0 * (MAX_LUX - lux) / MAX_LUX
    );
  }

  brightness = constrain(brightness, 0, 255);

  // Set LED brightness using PWM
  analogWrite(LED_PIN, brightness);

  // Display readings
  Serial.print("LDR Value: ");
  Serial.print(analogValue);

  Serial.print(" | Light: ");
  Serial.print(lux);
  Serial.print(" Lux");

  Serial.print(" | LED Brightness: ");
  Serial.println(brightness);

  delay(500);
}