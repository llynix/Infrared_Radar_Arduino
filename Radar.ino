// https://projecthub.arduino.cc/nimishac/ultrasonic-radar-with-arduino-19baa3

#include <Servo.h>

Servo myservo;

float distance;

int calculateDistance()
{
  // read A5's analog value and asign the value into sensorValue
  float sensorValue = analogRead(A5);

  //  https://docs.arduino.cc/built-in-examples/basics/ReadAnalogVoltage/
  //  * (5.0 / 1023.0)
  float voltage = sensorValue * (5.0 / 1023.0);

  // https://global.sharp/products/device/lineup/data/pdf/datasheet/gp2y0a21yk_e.pdf
  // https://www.makerguides.com/sharp-gp2y0a21yk0f-ir-distance-sensor-arduino-tutorial/
  //29.988 X POW(Volt , -1.173)
  distance = 29.988 * pow(voltage, -1.173);
  
  return distance;
}

void setup()
{
  myservo.attach(11);
  myservo.write(90);
  Serial.begin(9600);
  pinMode(A5, INPUT);
}

void loop()
{
 int i ;
 for (i=15; i<=165; i++)
 {
  myservo.write(i);
  delay(15);
  calculateDistance();
  Serial.print(i);
  Serial.print(",");
  Serial.print(distance);
  Serial.print(":");
 }
 for(i=165; i>=15; i--)
 {
  myservo.write(i);
  delay(15);
  calculateDistance();
  Serial.print(i);
  Serial.print(",");
  Serial.print(distance);
  Serial.print(":");
 }
}
