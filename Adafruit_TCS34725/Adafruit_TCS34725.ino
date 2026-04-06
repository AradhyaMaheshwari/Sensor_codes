#include <Wire.h>
#include "Adafruit_TCS34725.h"

// Initialize with specific integration time and gain values
// Integration time: Higher values provide higher resolution but take longer
Adafruit_TCS34725 tcs = Adafruit_TCS34725(TCS34725_INTEGRATIONTIME_700MS, TCS34725_GAIN_1X);

void setup() {
  Serial.begin(9600);

  if (tcs.begin()) {
    Serial.println("Found TCS34725 Color Sensor");
  } else {
    Serial.println("No TCS34725 found ... check your connections");
    while (1); 
  }
}

void loop() {
  uint16_t r, g, b, c, colorTemp, lux;

  // Read the raw sensor values
  tcs.getRawData(&r, &g, &b, &c);
  
  // Calculate color temperature and lux (brightness)
  colorTemp = tcs.calculateColorTemperature(r, g, b);
  lux = tcs.calculateLux(r, g, b);

  Serial.print("Color Temp: "); Serial.print(colorTemp, DEC); Serial.print(" K - ");
  Serial.print("Lux: "); Serial.print(lux, DEC); Serial.print(" - ");
  Serial.print("R: "); Serial.print(r, DEC); Serial.print(" ");
  Serial.print("G: "); Serial.print(g, DEC); Serial.print(" ");
  Serial.print("B: "); Serial.print(b, DEC); Serial.print(" ");
  Serial.print("C: "); Serial.print(c, DEC); Serial.println(" ");
  
  // Logic for a positive test result (Example: Purple/Violet shift)
  if (r > 100 && b > 100 && g < 80) {
     Serial.println(">>> ALERT: Significant Purple/Violet spectrum detected (Possible positive assay)");
  }

  delay(2000);
}