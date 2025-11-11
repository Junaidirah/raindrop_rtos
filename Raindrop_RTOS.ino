#include "config.h"         
#include "raindrop_sensor.h" 
#include "servo_control.h"   
#include "api_handler.h"     
#include "time_handler.h"    


// --- Jaringan & API ---
const char* ssid = "OrbitTULT";
const char* password = "AELab123"; 
const char* apiEndpoint = "https://domain-api-anda.com/endpoint";

// --- Pin Hardware ---
const int PIN_SENSOR_HUJAN = 34;
const int PIN_SERVO_1 = 13;
const int PIN_SERVO_2 = 12;

// --- Logika ---
const int AMBANG_BATAS_HUJAN = 2000; 
const int SENSOR_DRY_LIMIT = 4095; 
const int SENSOR_WET_LIMIT = 1500; 


const int SENSOR_READ_INTERVAL_MS = 120000;
const int API_SEND_INTERVAL_MS = 120000;
const int SERVO_CHECK_INTERVAL_MS = 100; 

// --- State ---
volatile int globalNilaiSensor = 4095;
volatile bool globalStateHujan = false; 

void setup() {
  Serial.begin(115200);
  Serial.println("Booting sistem RTOS...");

  setupRaindrop();
  setupServos();
  setupWifi();
  setupTime(); 

  xTaskCreate(
      taskReadRaindrop,
      "RaindropTask",
      2048, 
      NULL,
      2,
      NULL);

  // Task Servo
  xTaskCreate(
      taskControlServo,
      "ServoTask",
      2048, 
      NULL,
      2,
      NULL);

  // Task API
  xTaskCreate(
      taskKirimAPI,
      "APISendTask",
      4096,
      NULL,
      1,
      NULL);

  Serial.println("Setup selesai. Tiga task sudah berjalan.");
}


void loop() {
  vTaskDelay(1000 / portTICK_PERIOD_MS);
}