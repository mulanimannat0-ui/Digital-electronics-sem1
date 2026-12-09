
#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

Adafruit_MPU6050 mpu;

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  OLED_RESET
);

void setup() {
  Serial.begin(9600);
  Wire.begin();

  // Initialize MPU6050
  if (!mpu.begin()) {
    Serial.println("MPU6050 not found!");
    while (1);
  }

  // Initialize OLED
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED not found!");
    while (1);
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);

  Serial.println("MPU6050 Initialized!");
}

void loop() {
  sensors_event_t a, g, temp;

  // Read sensor data
  mpu.getEvent(&a, &g, &temp);

  // Print accelerometer values
  Serial.println("Accelerometer:");

  Serial.print("X: ");
  Serial.print(a.acceleration.x);
  Serial.print("  Y: ");
  Serial.print(a.acceleration.y);
  Serial.print("  Z: ");
  Serial.println(a.acceleration.z);

  // Print gyroscope values
  Serial.println("Gyroscope:");

  Serial.print("X: ");
  Serial.print(g.gyro.x);
  Serial.print("  Y: ");
  Serial.print(g.gyro.y);
  Serial.print("  Z: ");
  Serial.println(g.gyro.z);

  Serial.println("--------------------");

  // Display values on OLED
  display.clearDisplay();

  display.setCursor(0, 0);
  display.println("MPU6050 SENSOR");

  display.println("----------------");

  display.print("AX: ");
  display.println(a.acceleration.x);

  display.print("AY: ");
  display.println(a.acceleration.y);

  display.print("AZ: ");
  display.println(a.acceleration.z);

  display.print("GX: ");
  display.println(g.gyro.x);

  display.print("GY: ");
  display.println(g.gyro.y);

  display.print("GZ: ");
  display.println(g.gyro.z);

  display.display();

  delay(500);
}
