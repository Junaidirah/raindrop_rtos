#ifndef SERVO_CONTROL_H
#define SERVO_CONTROL_H

#include <Arduino.h>

// Fungsi untuk inisialisasi servo
void setupServos();

// Fungsi Task RTOS untuk mengontrol servo
void taskControlServo(void *parameter);

#endif