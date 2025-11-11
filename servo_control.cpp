#include "servo_control.h"
#include "config.h"
#include <ESP32Servo.h>

// Objek servo
static Servo servo1;
static Servo servo2;


static bool atapTertutup = false;

void setupServos() {
  servo1.attach(PIN_SERVO_1);
  servo2.attach(PIN_SERVO_2);
  
  servo1.write(0);
  servo2.write(0);
  atapTertutup = false;
  Serial.println("Modul Servo siap.");
}

void taskControlServo(void *parameter) {
  Serial.printf("Task Servo dimulai (interval: %d ms).\n", SERVO_CHECK_INTERVAL_MS);
  
  for (;;) {
    if (globalStateHujan == true) {
      if (atapTertutup == false) {
        // Posisi servo masih 0, padahal seharusnya 180.
        Serial.println("Servo: Menutup atap (180).");
        servo1.write(180);
        servo2.write(180);
        atapTertutup = true; 
      }
    } else {
      // Sensor bilang kering.
      if (atapTertutup == true) {
        // Posisi servo masih 180, padahal seharusnya 0.
        Serial.println("Servo: Membuka atap (0).");
        servo1.write(0);
        servo2.write(0);
        atapTertutup = false; 
      }
    }
    vTaskDelay(SERVO_CHECK_INTERVAL_MS / portTICK_PERIOD_MS); 
  }
}