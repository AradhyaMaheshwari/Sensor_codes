const int mq4Pin = A1;

void setup() {
  Serial.begin(9600);
  Serial.println("MQ-4 Warming up...");
  delay(20000); // 20-second warm-up for simulation; real sensor needs minutes
}

void loop() {
  int sensorValue = analogRead(mq4Pin);
  float voltage = sensorValue * (5.0 / 1023.0);
  
  Serial.print("Methane Raw Value: ");
  Serial.print(sensorValue);
  Serial.print(" | Voltage: ");
  Serial.println(voltage);

  if (sensorValue > 400) {
    Serial.println(">>> WARNING: Methane Spike Detected!");
  }
  delay(1000);
}