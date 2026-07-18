#include "motor.h"

Motor::Motor(uint8_t InputA, uint8_t InputB, uint8_t SpeedPin, uint16_t Speed)
{
  this->InputA = InputA;
  this->InputB = InputB;
  this->SpeedPin = SpeedPin;
  this->Speed = Speed;
}

void Motor::init()
{
  pinMode(InputA, OUTPUT);
  pinMode(InputB, OUTPUT);
  pinMode(SpeedPin, OUTPUT);
}

void Motor::moveForward()
{
  digitalWrite(InputA, HIGH);
  digitalWrite(InputB, LOW);
  analogWrite(SpeedPin, Speed);
}

void Motor::moveBackward()
{
  digitalWrite(InputA, LOW);
  digitalWrite(InputB, HIGH);
  analogWrite(SpeedPin, Speed);
}

void Motor::moveStop()
{
  digitalWrite(InputA, LOW);
  digitalWrite(InputB, LOW);
  analogWrite(SpeedPin, 0);
}