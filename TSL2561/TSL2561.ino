#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_TSL2561_U.h>

Adafruit_TSL2561_Unified tsl = Adafruit_TSL2561_Unified(TSL2561_ADDR_FLOAT, 12345);

void setup() {
  Serial.begin(9600);
  if(!tsl.begin()) {
    Serial.print("TSL2561 not found!");
    while(1);
  }
  tsl.enableAutoRange(true);          
  tsl.setIntegrationTime(TSL2561_INTEGRATIONTIME_13MS); 
}

void loop() {
  sensors_event_t event;
  tsl.getEvent(&event);

  if (event.light) {
    Serial.print(event.light); Serial.println(" lux");
  } else {
    Serial.println("Sensor overload or no light");
  }
  delay(1000);
}