#ifndef MOTOR_H
#define MOTOR_H

#include <Arduino.h>

class Motor
{
  private:
    uint8_t InputA;
    uint8_t InputB;
    uint8_t SpeedPin;
    uint16_t Speed;

  public:
    Motor() {}
    Motor(uint8_t InputA, uint8_t InputB, uint8_t SpeedPin, uint16_t Speed);
    void init();
    void moveForward();
    void moveBackward();
    void moveStop();
};

#endif