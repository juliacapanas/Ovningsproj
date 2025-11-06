/*
* Name: Övningsprojekt
* Author: Julia Capanas
* Date: 2025-10-8
* Description: This project uses a ds3231 to measure time and displays the time to an 1306 oled display, 
* Further, it measures temprature and displays a mapped value to a 9g-servo-motor
*/

// Include Libraries
#include <RTClib.h>
#include <Wire.h>
#include <U8glib.h>
#include <Servo.h>

// Init constants
const int buzzerPin = 7;
const int servoPin = 9;

// Init global variables
float currentTemp = 0;

// Function prototypes
void moodServo(float value);
void drawMood(float value);
String getTime();
float getTemp();
void oledWrite(String text);
void servoWrite(float value);

// Construct objects
RTC_DS3231 rtc;
U8GLIB_SSD1306_128X64 u8g(U8G_I2C_OPT_NO_ACK);
Servo servo;

void setup() {

  pinMode(buzzerPin, OUTPUT);
  Serial.begin(9600);
  Wire.begin();

  rtc.begin();
  servo.attach(servoPin);


  rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
  u8g.setFont(u8g_font_helvB10);
}

void loop() {
  currentTemp = rtc.getTemperature();
  
  // Visa tid och temperatur
  String timeandTemp = getTime() + " " + String(currentTemp, 1) + " C" + char(176);
  oledWrite(timeandTemp);

  // Röra servo baserad på mood 
  moodServo(currentTemp);

  moodSound(currentTemp);

  Serial.println(timeandTemp);

  delay(500);
}

String getTime() {
  DateTime now = rtc.now();
  return String(now.hour()) + ":" + String(now.minute()) + ":" + String(now.second());
}

float getTemp() {
  return rtc.getTemperature();
}

void oledWrite(String text) {
  u8g.firstPage();
  do {
    u8g.drawStr(0, 30, text.c_str());
    drawMood(currentTemp); 
  } while (u8g.nextPage());
}

void servoWrite(float value) {
  int angle = map((int)value, 0, 50, 0, 180);
  servo.write(angle);

  Serial.print("Servo angle: ");
  Serial.println(angle);
}

void moodServo(float value) {
  int angle;
  
  if (value < 20) {
    angle = 0;    // Kallt
  } else if (value >= 20 && value <= 25) {
    angle = 90;   // Lagom/Neutral
  } else {
    angle = 180;  // Varm
  }

  servo.write(angle);
  Serial.print("Mood servo angle: ");
  Serial.println(angle);
}
void drawMood(float value) {
  // Rita huvudet
  u8g.drawCircle(60, 50, 8);

  // Rita ögonen
  u8g.drawCircle(57, 48, 1); 
  u8g.drawCircle(63, 48, 1); 

  
  if (value < 20) {
    // Ledsen emoji innebär att det är kallt
    u8g.drawLine(57, 53, 63, 53);
    u8g.drawLine(57, 53, 60, 51);      
    u8g.drawLine(60, 51, 63, 53);      
  } else if (value >= 20 && value <= 25) {
    // Neutral emoji innebär att det är lagom temperatur
    u8g.drawLine(57, 52, 63, 52); 
  } else {
    // Glad emoji innebär att det är varm
    u8g.drawLine(57, 52, 60, 55); 
    u8g.drawLine(60, 55, 63, 52); 
  }
} 
void moodSound(float temp) {
  if (temp < 20) {
    // Kallt - långsam och ledsen melodi
    tone(buzzerPin, 300, 300);
    delay(350);
    tone(buzzerPin, 250, 400);
    delay(450);
    tone(buzzerPin, 200, 500);
    delay(600);
  } 
  else if (temp >= 20 && temp <= 25) {
    // Lagom/Neutral - kort och glad melodi
    tone(buzzerPin, 600, 200);
    delay(250);
    tone(buzzerPin, 800, 200);
    delay(250);
    tone(buzzerPin, 1000, 300);
    delay(350);
  } 
  else {
    // Varm - snabb och energetiskt melodi
    tone(buzzerPin, 1000, 200);
    delay(250);
    tone(buzzerPin, 1200, 200);
    delay(250);
    tone(buzzerPin, 1400, 200);
    delay(250);
    tone(buzzerPin, 1600, 300);
    delay(350);
  }
}