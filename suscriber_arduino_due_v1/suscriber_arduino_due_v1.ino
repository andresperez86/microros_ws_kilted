#include <micro_ros_arduino.h>
#include <Arduino.h>

#include <rcl/rcl.h>
#include <rcl/error_handling.h>
#include <rclc/rclc.h>
#include <rclc/executor.h>
#include <std_msgs/msg/int32.h>

#include "motor.h"

// =========================
// Motores (ajustados para Arduino Due)
// =========================
Motor wheelFrontRight(22, 23, 6, 255);
Motor wheelFrontLeft(24, 25, 7, 255);
Motor wheelBackRight(26, 27, 8, 255);
Motor wheelBackLeft(28, 29, 9, 255);

// =========================
// micro-ROS
// =========================
rcl_subscription_t subscriber;
std_msgs__msg__Int32 msg;
rclc_executor_t executor;
rclc_support_t support;
rcl_allocator_t allocator;
rcl_node_t node;

// =========================
// LED de estado
// =========================
#define LED_PIN 13

// =========================
// Macros de verificación
// =========================
#define RCCHECK(fn) { rcl_ret_t temp_rc = fn; if ((temp_rc != RCL_RET_OK)) { error_loop(); } }
#define RCSOFTCHECK(fn) { rcl_ret_t temp_rc = fn; if ((temp_rc != RCL_RET_OK)) {} }

// =========================
// Funciones de control de motores
// =========================
void move_all_forward()
{
  wheelFrontRight.moveForward();
  wheelFrontLeft.moveForward();
  wheelBackRight.moveForward();
  wheelBackLeft.moveForward();
}

void move_all_backward()
{
  wheelFrontRight.moveBackward();
  wheelFrontLeft.moveBackward();
  wheelBackRight.moveBackward();
  wheelBackLeft.moveBackward();
}

void stop_all()
{
  wheelFrontRight.moveStop();
  wheelFrontLeft.moveStop();
  wheelBackRight.moveStop();
  wheelBackLeft.moveStop();
}

// =========================
// Callback del subscriber
// =========================
void subscription_callback(const void * msgin)
{
  const std_msgs__msg__Int32 * incoming_msg = (const std_msgs__msg__Int32 *)msgin;

  if (incoming_msg->data == 1)
  {
    move_all_forward();
    digitalWrite(LED_PIN, HIGH);
  }
  else if (incoming_msg->data == -1)
  {
    move_all_backward();
    digitalWrite(LED_PIN, HIGH);
  }
  else
  {
    stop_all();
    digitalWrite(LED_PIN, LOW);
  }
}

// =========================
// Error loop
// =========================
void error_loop()
{
  while (1)
  {
    digitalWrite(LED_PIN, !digitalRead(LED_PIN));
    delay(250);
  }
}

void setup()
{
  // PWM explícito para Due
  analogWriteResolution(8);

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  // Inicialización de motores
  wheelFrontRight.init();
  wheelFrontLeft.init();
  wheelBackRight.init();
  wheelBackLeft.init();

  stop_all();

  // Transporte serial micro-ROS
  set_microros_transports();

  delay(2000);

  allocator = rcl_get_default_allocator();

  RCCHECK(rclc_support_init(&support, 0, NULL, &allocator));
  RCCHECK(rclc_node_init_default(&node, "arduino_due_motor_node", "", &support));

  RCCHECK(rclc_subscription_init_default(
    &subscriber,
    &node,
    ROSIDL_GET_MSG_TYPE_SUPPORT(std_msgs, msg, Int32),
    "/motor_cmd"
  ));

  RCCHECK(rclc_executor_init(&executor, &support.context, 1, &allocator));
  RCCHECK(rclc_executor_add_subscription(
    &executor,
    &subscriber,
    &msg,
    &subscription_callback,
    ON_NEW_DATA
  ));
}

void loop()
{
  delay(10);
  RCSOFTCHECK(rclc_executor_spin_some(&executor, RCL_MS_TO_NS(10)));
}
