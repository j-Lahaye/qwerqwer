#include <Wire.h>
#include <LiquidCrystal.h>

// LiquidCrystal(rs, e, d4, d5, d6, d7)
LiquidCrystal lcd(2, 3, 4, 5, 6, 7);

const int trig1 = 13;
const int echo1 = 12;

const int trig2 = 11;
const int echo2 = 10;

float sensor1 = 0;
float sensor2 = 0;

String stopMsg = "Boats STOP";
String goMsg = "Boats GO";

volatile bool showGo = false;
volatile bool showStop = false;

//float getDistance(int trigPin, int echoPin);
float getDistance(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 25000);

  if (duration == 0) {
    return -1;
  }

  return duration / 148.0; // inches
}

void requestEvent() {
  Wire.write((byte*)&sensor1, 4);
  Wire.write((byte*)&sensor2, 4);
}

void receiveEvent(int howMany) {
  while (Wire.available()) {
    int cmd = Wire.read();

    if (cmd == 1) {
      showGo = true;
      showStop = false;
    }
    else if (cmd == 2) {
      showStop = true;
      showGo = false;
    }
  }
}


void setup() {
  Serial.begin(9600);
  Wire.begin(0x08);
  Wire.onRequest(requestEvent);
  Wire.onReceive(receiveEvent);

  pinMode(trig1, OUTPUT);
  pinMode(echo1, INPUT);
  pinMode(trig2, OUTPUT);
  pinMode(echo2, INPUT);

  digitalWrite(trig1, LOW);
  digitalWrite(trig2, LOW);

  lcd.begin(16, 2);
  lcd.clear();
  lcd.print(stopMsg);  
}

void loop() {

  if (showGo) {
    lcd.clear();
    lcd.print(goMsg);
    showGo = false;
  }

  if (showStop) {
    lcd.clear();
    lcd.print(stopMsg);
    showStop = false;
  }

  sensor1 = getDistance(trig1, echo1);
  delay(60);
  sensor2 = getDistance(trig2, echo2);
  delay(60);

  Serial.print("S1: ");
  Serial.print(sensor1);
  Serial.print("   S2: ");
  Serial.println(sensor2);

  delay(250);
}

