const int AirValue = 600;   // Determine this by holding sensor in air
const int WaterValue = 250; // Determine this by placing sensor in water
int soilMoistureValue = 0;
int soilmoisturepercent = 0;

void setup() {
  Serial.begin(9600);
}

void loop() {
  soilMoistureValue = analogRead(A0); 
  soilmoisturepercent = map(soilMoistureValue, AirValue, WaterValue, 0, 100);

  if(soilmoisturepercent >= 100) {
    Serial.println("100 % (Saturated)");
  } else if(soilmoisturepercent <= 0) {
    Serial.println("0 % (Dry)");
  } else {
    Serial.print(soilmoisturepercent);
    Serial.println("%");
  }
  delay(1000);
}