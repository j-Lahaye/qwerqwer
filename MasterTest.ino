#include <Wire.h>

// A struct to hold the two floats received from the slave
struct SensorData {
  float s1;
  float s2;
};

void sendCommand(byte cmd) {
  Wire.beginTransmission(0x08);  
  Wire.write(cmd);               
  Wire.endTransmission();
}

SensorData getSensorData() {
  SensorData d;

 
  Wire.requestFrom(0x08, 8);

  if (Wire.available() == 8) {
    Wire.readBytes((char*)&d.s1, 4);   // read float1
    Wire.readBytes((char*)&d.s2, 4);   // read float2
  } else {
    d.s1 = -1;
    d.s2 = -1;
  }

  return d;
}



void setup() {
  Serial.begin(9600);
  Wire.begin(); 

  delay(500);
  Serial.println("Master Ready.");

  sendCommand(2);
}

void loop() {

  SensorData d = getSensorData();

  Serial.print("Sensor 1: ");
  Serial.print(d.s1);
  Serial.print("   Sensor 2: ");
  Serial.println(d.s2);

  if (d.s1 > 0 && d.s1 < 10) {
    sendCommand(2);
  }


  if (d.s2 > 0 && d.s2 > 15) {
    sendCommand(1);
  }

  delay(300);
}
