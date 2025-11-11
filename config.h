#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>

// ===================================
// PENGATURAN JARINGAN & API
// ===================================
extern const char* ssid;
extern const char* password;
extern const char* apiEndpoint;

// ===================================
// PENGATURAN PIN HARDWARE
// ===================================
extern const int PIN_SENSOR_HUJAN;
extern const int PIN_SERVO_1;
extern const int PIN_SERVO_2;

// ===================================
// PENGATURAN LOGIKA
// ===================================
extern const int AMBANG_BATAS_HUJAN; 
extern const int SENSOR_DRY_LIMIT;
extern const int SENSOR_WET_LIMIT; 

// Interval pembacaan sensor
extern const int SENSOR_READ_INTERVAL_MS;

// Interval pengiriman data ke API
extern const int API_SEND_INTERVAL_MS;

// Interval pengecekan servo
extern const int SERVO_CHECK_INTERVAL_MS;

// ===================================
// VARIABEL GLOBAL (STATE)
// ===================================
extern volatile int globalNilaiSensor;
extern volatile bool globalStateHujan;

#endif