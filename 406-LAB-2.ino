const int sensorPin = A0;   // Sensor signal pin connected to Analog pin A0

//Threshold definitions (in percentage)
const int LOW_LEVEL = 25;
const int MEDIUM_LEVEL = 75;
const int HIGH_LEVEL = 95;

//Variables for rate of change calculation
int prevLevel = 0;               // Previous mapped water level (%)
unsigned long prevTime = 0;      // Previous time in milliseconds

void setup() {
  // Initialize Serial communication for Serial Monitor and Plotter
  Serial.begin(9600);
  delay(1000); // Small delay to stabilize sensor readings

  // Initialize baseline readings
  int sensorValue = analogRead(sensorPin);
  prevLevel = map(sensorValue, 0, 1023, 0, 100);
  prevTime = millis();

  Serial.println("Water Level Monitoring Started...");
}

void loop() {
  // 1. Read sensor and map to percentage 
  int sensorValue = analogRead(sensorPin);
  int waterPercent = map(sensorValue, 0, 1023, 0, 100);

  //  2. Calculate rate of change (Task 3) 
  unsigned long currTime = millis();
  float timeDiff = (currTime - prevTime) / 1000.0;   // seconds
  float rateOfChange = (waterPercent - prevLevel) / timeDiff; // % per sec

  // 3. Water Level Alarms (Task 2) 
  if (waterPercent <= LOW_LEVEL) {
    Serial.println("ALERT: Water Level LOW!");
  } else if (waterPercent > LOW_LEVEL && waterPercent <= MEDIUM_LEVEL) {
    Serial.println("Water Level: MEDIUM");
  } else if (waterPercent > MEDIUM_LEVEL && waterPercent <= HIGH_LEVEL) {
    Serial.println("Water Level: HIGH");
  } else {
    Serial.println("ALERT: Water Overflow Imminent!");
  }

  //  4. Print for Serial Plotter (Task 1 + 3 visualization) 
  // Format: rawValue,percentage,rateOfChange
  Serial.print(sensorValue);
  Serial.print(",");
  Serial.print(waterPercent);
  Serial.print(",");
  Serial.println(rateOfChange);

  // 5. Update previous values 
  prevLevel = waterPercent;
  prevTime = currTime;

  //  6. Delay between readings 
  delay(500);
}
