int uvPin = A2;
int refPin = A3;

void setup() {
  Serial.begin(9600);
}

void loop() {
  int uvLevel = analogRead(uvPin);
  int refLevel = analogRead(refPin);

  // Calculate voltage based on the 3.3V reference
  float outputVoltage = 3.3 / refLevel * uvLevel;
  
  // Map voltage (0.99V to 2.8V) to UV Intensity (0 to 15 mW/cm^2)
  float uvIntensity = mapfloat(outputVoltage, 0.99, 2.8, 0.0, 15.0);

  Serial.print("UV Intensity: ");
  Serial.print(uvIntensity);
  Serial.println(" mW/cm^2");
  delay(1000);
}

float mapfloat(float x, float in_min, float in_max, float out_min, float out_max) {
  return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}