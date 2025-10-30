#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_SSD1306.h>


#define SDA_PIN 8
#define SCL_PIN 9


#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C  


Adafruit_MPU6050 mpu;
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

void setup() {
  Serial.begin(115200);
  Wire.begin(SDA_PIN, SCL_PIN);

  
  if (!mpu.begin()) {
    Serial.println("Failed to find MPU6050 chip");
    while (1) delay(10);
  }
  Serial.println("MPU6050 Found!");

  mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
  mpu.setGyroRange(MPU6050_RANGE_500_DEG);
  mpu.setFilterBandwidth(MPU6050_BAND_5_HZ); 


  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println("SSD1306 allocation failed");
    while (1) delay(10);
  }
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println("MPU6050 + OLED Ready!");
  display.display();

  delay(1000);
}

void loop() {
  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);

 
  Serial.print("X: ");
  Serial.print(a.acceleration.x);
  Serial.print(", Y: ");
  Serial.println(a.acceleration.y);


  display.clearDisplay();
  display.setCursor(0, 0);
  display.setTextSize(1);
  display.println("MPU6050 Data:");

  display.setCursor(0, 16);
  display.print("Accel X: ");
  display.print(a.acceleration.x, 2);
  display.println(" m/s²");

  display.setCursor(0, 28);
  display.print("Accel Y: ");
  display.print(a.acceleration.y, 2);
  display.println(" m/s²");

  display.setCursor(0, 40);
  display.print("Temp: ");
  display.print(temp.temperature, 1);
  display.println(" °C");

  display.display();

  delay(100); 
}
