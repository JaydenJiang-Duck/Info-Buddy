#include <DHT11.h>
#include <Wire.h>
#include <RTClib.h>

//adafruit
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

//define
#define sw 128
#define sh 64

//variables
int num = 0;
const int potPin = A1;
const int buzzerPin = A2

//lists
String names[] = {"TIME", "DATE", "HUMIDITY", "TEMPERATURE (C)", "TEMPERATURE (F)"};

//declarations
DHT11 dht11(2);
RTC_DS3231 rtc;
Adafruit_SSD1306 display(sw, sh, &Wire, -1);

void setup() {

  //start stuff
  Serial.begin(9600);
  rtc.begin();
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);

  //pins
  pinMode(potPin, INPUT);

  //changes
  rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
  display.setTextColor(SSD1306_WHITE);
}

void loop() {
  display.clearDisplay();
  int humid = 0;
  int temp = 0;
  int result = dht11.readTemperatureHumidity(temp, humid);
  DateTime now = rtc.now();

  //Serial.print("Humidity: ");
  //Serial.print(humid);
  //Serial.print("%");

  //Serial.print("  Temperature: ");
  //Serial.print(temp);
  //Serial.println("C");

  int raw = analogRead(potPin);
  num = map(raw, 0, 4095, 0, 4);

  Serial.println(num);

  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println(names[num]);

  //main
  display.setTextSize(4);
  display.setCursor(0, 25);

  if (names[num] == "TIME"){
    display.setTextSize(4);
    display.print(now.hour());
    display.print(":");

    if (now.minute() < 10) {
      display.print("0");
    }
    display.print(now.minute());
  }
  else if (names[num] == "DATE"){
    display.setTextSize(4);
    display.print(now.month());
    display.print(".");
    display.print(now.day());
  }
  else if (names[num] == "HUMIDITY"){
    display.print(humid);
    display.println(F("%"));
  } 
  else if (names[num] == "TEMPERATURE (C)") {
    display.print(temp);
    display.println(F(" C"));
  }
  else{
    display.print((temp*(9/5))+32);
    display.println(F(" F"));
  }

  display.display();
  delay(25);

}
