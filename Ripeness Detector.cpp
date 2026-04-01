#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Initialize the I2C LCD
LiquidCrystal_I2C lcd(0x27, 16, 2); // Change 0x27 to your LCD's I2C address if different

// Define pins for the TCS3200 sensor
#define S0 4
#define S1 5
#define S2 6
#define S3 7
#define OUT 8

// RGB color thresholds for apples, bananas, and oranges
int appleR_min = 50, appleR_max = 80;
int appleG_min = 84,  appleG_max = 108;
int appleB_min = 76,  appleB_max = 100;

int bananaR_min = 30, bananaR_max = 80;
int bananaG_min = 200, bananaG_max = 255;
int bananaB_min = 40, bananaB_max = 90;

int orangeR_min = 35, orangeR_max = 75;
int orangeG_min = 100, orangeG_max = 150;
int orangeB_min = 50,  orangeB_max = 100;

// To store RGB values
int red, green, blue;

void setup() {
  // Initialize the I2C LCD
  
  lcd.init(); 
  lcd.backlight(); 

  // Set the TCS3200 pins as outputs
  pinMode(S0, OUTPUT); 
  pinMode(S1, OUTPUT);
  pinMode(S2, OUTPUT);
  pinMode(S3, OUTPUT);
  pinMode(OUT, INPUT);

  // Set frequency scaling to 20%
  digitalWrite(S0, HIGH);
  digitalWrite(S1, LOW);

  // Initialize LED pin
  pinMode(LED_BUILTIN, OUTPUT);

  // Print initial message to LCD
  lcd.setCursor(0, 0);
  lcd.print("Fruit Detector");
}

void loop() {
  // Read RGB components
  digitalWrite(S2, LOW);
  digitalWrite(S3, LOW);
  red = pulseIn(OUT, LOW);

  digitalWrite(S2, HIGH);
  digitalWrite(S3, HIGH);
  green = pulseIn(OUT, LOW);

  digitalWrite(S2, LOW);
  digitalWrite(S3, HIGH);
  blue = pulseIn(OUT, LOW);

  // Check if the sensor readings are valid
  if (red > 0 && green > 0 && blue > 0) {
    // Determine the fruit type
    String fruit = "Unknown";
    if (red >= appleR_min || red <= appleR_max ||
        green >= appleG_min || green <= appleG_max ||
        blue >= appleB_min || blue <= appleB_max) {
      fruit = "Apple";
      digitalWrite(LED_BUILTIN, HIGH);
    } else if (red >= bananaR_min || red <= bananaR_max ||
               green >= bananaG_min || green <= bananaG_max ||
               blue >= bananaB_min || blue <= bananaB_max) {
      fruit = "Banana";
      digitalWrite(LED_BUILTIN, HIGH);
    } else if (red >= orangeR_min || red <= orangeR_max ||
               green >= orangeG_min || green <= orangeG_max ||
               blue >= orangeB_min || blue <= orangeB_max) {
      fruit = "Orange";
      digitalWrite(LED_BUILTIN, HIGH);
    } else {
      digitalWrite(LED_BUILTIN, LOW);
    }

    // Update the LCD display
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Fruit: " + fruit);
  } else {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Reading Error");
    digitalWrite(LED_BUILTIN, LOW);
  }

  delay(1000); // Delay before the next reading
}