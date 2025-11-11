/*
* Name: Övningsprojekt
* Author: Julia Capanas
* Date: 2025-10-8
* Description: This project uses a ds3231 to measure time and displays the time to an 1306 oled display, 
* Further, it measures temprature and displays a mapped value to a 9g-servo-motor
*/

// Include Libraries - bibliotek som används för klocka, skärm och servo
#include <RTClib.h>
#include <Wire.h>
#include <U8glib.h>
#include <Servo.h>

// Init constants - pinnar för buzzar och servo
const int buzzerPin = 7;
const int servoPin = 9;

// Init global variables - här lagras temperatur
float currentTemp = 0;

// Function prototypes - här är funktioner som används längre ner i koden
void moodServo(float value);
void drawMood(float value);
String getTime();
float getTemp();
void oledWrite(String text);
void servoWrite(float value);

// Skapa objekt för klocka, display och servo
RTC_DS3231 rtc;
U8GLIB_SSD1306_128X64 u8g(U8G_I2C_OPT_NO_ACK);
Servo servo;

void setup() {
  //Sätt upp pin-lägen och starta kommunikationen
  pinMode(buzzerPin, OUTPUT);
  Serial.begin(9600);
  Wire.begin();

  rtc.begin(); // Starta realtidsklockan
  servo.attach(servoPin); //Koppla servot till pin nummer 9

  // Ställer in tiden till datorns nuvarande tid
  rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));

  // Fonten till OLED-displayen
  u8g.setFont(u8g_font_helvB10);
}

void loop() {
  // Läser current temperatur från RTC
  currentTemp = rtc.getTemperature();
  
  // Visa tid och temperatur på displayen
  String timeandTemp = getTime() + " " + String(currentTemp, 1) + " C" + char(176);
  oledWrite(timeandTemp);

  // Flyttar servot beroende på temperaturen (mood)
  moodServo(currentTemp);
  // Spelar olika ljud beroende på temperaturen
  moodSound(currentTemp);
  // Skriver ut info till datorns seriella monitor

  Serial.println(timeandTemp);
  // Väntar en halvsekund innan nästa update
  delay(500);
}

String getTime() {
  // Hämtar current tid från klockan
  DateTime now = rtc.now();
  return String(now.hour()) + ":" + String(now.minute()) + ":" + String(now.second());
}

float getTemp() {
  //Hämtar current temperatur
  return rtc.getTemperature();
}

void oledWrite(String text) {
  // Ritar om displayen
  u8g.firstPage();
  do {
    // Skriv ut texten (tid och temp)
    u8g.drawStr(0, 30, text.c_str());

    // Rita emoji beroende på temperatur
    drawMood(currentTemp); 
  } while (u8g.nextPage());
}

void servoWrite(float value) {
  // Mappar temperaturvärdet till ett servo-vinkelvärde
  int angle = map((int)value, 0, 50, 0, 180);
  servo.write(angle);

  // Visar vinkel i seriella monitor
  Serial.print("Servo angle: ");
  Serial.println(angle);
}

void moodServo(float value) {
  int angle;
  
  // Ändra servovinkeln beroende på temperatur
  if (value < 20) {
    angle = 0;    // Kallt - servo pekar åt ena hållet
  } else if (value >= 20 && value <= 25) {
    angle = 90;   // Lagom/Neutral - servo i mitten
  } else {
    angle = 180;  // Varm - servo pekar åt andra hållet
  }

  servo.write(angle);
  Serial.print("Mood servo angle: ");
  Serial.println(angle);
}
void drawMood(float value) {
  // Ritar huvudet (emoji)
  u8g.drawCircle(60, 50, 8);

  // Ritar ögonen
  u8g.drawCircle(57, 48, 1); 
  u8g.drawCircle(63, 48, 1); 

  // If-sats, elsif och else för att rita olika munnar beroende på temperatur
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
  // Spelar olika melodier beroende på temperatur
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