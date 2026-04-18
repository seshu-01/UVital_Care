
#include <Adafruit_Sensor.h>   //For temp sensor
#include <DHT.h>     //Temp sensor
#include <DHT_U.h>   //Temp sensor

#define DHTPIN 2
#define DHTTYPE DHT11
#define MOTOR_PIN 3
#define LED_PIN 4
#define UV_OUT A0
#define REF_3V3 A1 

const int SKIN_TYPE = 1;    //SKIN TYPE
float cumulativeUVLimit;
float totalUVEnergy = 0.0; 
unsigned long lastMillis = 0;

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(9600);     //Baud rate
  pinMode(MOTOR_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);
  dht.begin();

  // Thresholds in mJ/cm^2 (MED)
  if (SKIN_TYPE == 1) cumulativeUVLimit = 20.0;
  else if (SKIN_TYPE == 2) cumulativeUVLimit = 30.0;
  else cumulativeUVLimit = 50.0;

  Serial.println("UVital Care: Initialized");
}

void loop() {
  unsigned long currentMillis = millis();
  // DeltaTime in hours (UV dose is usually per hour)
  float deltaTimeHours = (currentMillis - lastMillis) / 3600000.0; 
  lastMillis = currentMillis;

  // 1. Read Sensors
  float humidity = dht.readHumidity();
  float tempC = dht.readTemperature();
  float heatIndex = dht.computeHeatIndex(tempC, humidity, false) - 7;

  int uvRaw = analogRead(UV_OUT);
  int refRaw = analogRead(REF_3V3);
  
  // 2. Accurate Voltage Math
  float outputVoltage = (3.3 / refRaw) * uvRaw;
  
  // 3. Map Voltage to UV Intensity (0.99V = UV 0, 2.8V = UV 15)
  float uvIntensity = (outputVoltage - 0.99) * (15.0 - 0.0) / (2.8 - 0.99) + 0.0;

  // --- NOISE FILTER ---
  if (uvIntensity < 0.2) uvIntensity = 0.0; 

  // 4. Update Cumulative Dose
  totalUVEnergy += (uvIntensity * deltaTimeHours);    //UV energy 

  // 5. Debug to Serial
  Serial.print("UV: "); Serial.print(uvIntensity, 2);
  Serial.print(" | Total: "); Serial.print(totalUVEnergy, 4);
  Serial.print(" | Heat: "); Serial.println(heatIndex, 1);

  // 6. Alert Logic
  if (totalUVEnergy >= cumulativeUVLimit) {
    digitalWrite(LED_PIN, HIGH); // Danger: UV Limit reached
    triggerVibration(500); // Long pulse
  } 
  else if (heatIndex > 32.0) {
    digitalWrite(LED_PIN, (millis() / 400) % 2); // Blink for Heat
    triggerVibration(50); // Short pulse
  } 
  else {
    digitalWrite(LED_PIN, LOW);
    
  }

  delay(1000); 
}



void triggerVibration(int duration) {
  digitalWrite(MOTOR_PIN, HIGH);
  delay(duration);
  digitalWrite(MOTOR_PIN, LOW);
}