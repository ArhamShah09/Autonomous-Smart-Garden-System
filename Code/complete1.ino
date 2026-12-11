#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Define pins
#define SOIL_MOISTURE_PIN A1
#define LDR_PIN A2
#define PUMP_RELAY_PIN 3  // Pin connected to the relay module

// Initialize the LCD with I2C address 0x27 and specify a 16x2 display
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  // Start serial communication
  Serial.begin(9600);

  // Initialize the relay pin for water pump control
  pinMode(PUMP_RELAY_PIN, OUTPUT);
  digitalWrite(PUMP_RELAY_PIN, HIGH);  // Turn off the pump initially

  // Initialize the LCD
  lcd.begin(16,2);
  lcd.backlight(); // Turn on the LCD backlight

  // Print a welcome message
  Serial.println("Initializing...");
  lcd.setCursor(0, 0);
  lcd.print("Initializing...");
  delay(2000);
}

void loop() {
  // Read soil moisture
  int soilMoistureValue = analogRead(SOIL_MOISTURE_PIN);
  int soilMoisturePercent = map(soilMoistureValue, 1023, 0, 0, 100);  // Adjust if needed

  // Read LDR value
  int ldrValue = analogRead(LDR_PIN);
  int lightIntensity = map(ldrValue, 0, 1023, 0, 100); // Adjust for desired intensity range

  // Determine pump status and control water pump based on soil moisture threshold
  bool pumpStatus = soilMoisturePercent > 30;  // Pump ON if soil moisture is above threshold
  digitalWrite(PUMP_RELAY_PIN, pumpStatus ? LOW : HIGH);

  // Prepare a short display text for soil moisture and pump status
  String moistureText = "Soil: " + String(soilMoisturePercent) + "%";
  String pumpText = pumpStatus ? "Pump:0" : "Pump:1";

  // Print to Serial Monitor for debugging
  Serial.print("Soil Moisture: ");
  Serial.print(soilMoisturePercent);
  Serial.print("%, ");
  Serial.println(pumpStatus ? "Pump: OFF" : "Pump: ON");

  Serial.print("Light Intensity: ");
  Serial.print(lightIntensity);
  Serial.println("%");

  // Display soil moisture and pump status on the first line of LCD
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(moistureText);
  lcd.setCursor(10, 0);  // Position for pump status to fit in the same line
  lcd.print(pumpText);

  // Display light intensity on the second line of LCD
  lcd.setCursor(0, 1);
  lcd.print("Light: ");
  lcd.print(lightIntensity);
  lcd.print("%");

  // Delay before the next reading
  delay(2000);
}
