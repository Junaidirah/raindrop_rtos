#include "api_handler.h"
#include "config.h"     
#include "certs.h"        
#include "time_handler.h"
#include <WiFi.h>
#include <HTTPClient.h>


void setupWifi() {
  Serial.print("Menyambungkan ke WiFi ");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi terhubung!");
  Serial.print("Alamat IP: ");
  Serial.println(WiFi.localIP());
}

void taskKirimAPI(void *parameter) {
  Serial.printf("Task API dimulai (interval: %d ms).\n", API_SEND_INTERVAL_MS);
  
  for (;;) {
    if(ntp.update()) {
      rtc.setTime(ntp.getEpochTime());
      Serial.println("[API Task] Sinkronisasi ulang NTP sukses.");
    }

    if (WiFi.status() == WL_CONNECTED) {
      HTTPClient http;

      http.begin(apiEndpoint, root_ca_cert); 
      http.addHeader("Content-Type", "application/json");

      int nilaiSensorSekarang = globalNilaiSensor;
      bool statusHujanSekarang = globalStateHujan;
      String timestamp = get_date_time(0);
      long wetnessPercent = map(nilaiSensorSekarang, 
                                SENSOR_DRY_LIMIT, SENSOR_WET_LIMIT, 
                                0, 100);
      wetnessPercent = constrain(wetnessPercent, 0, 100);

      String jsonData = "{\"timestamp\":\"" + timestamp + "\"" + 
                        ", \"sensorRaw\":" + String(nilaiSensorSekarang) + 
                        ", \"sensorPercent\":" + String(wetnessPercent) + 
                        ", \"statusHujan\":" + (statusHujanSekarang ? "\"HUJAN\"" : "\"KERING\"") + "}";
      
      // --- Pengiriman Data ---
      int httpResponseCode = http.POST(jsonData);

      if (httpResponseCode > 0) {
        Serial.printf("[API Task] POST sukses, Data: %s\n", jsonData.c_str());
      } else {
        Serial.printf("[API Task] POST gagal, error: %s\n", http.errorToString(httpResponseCode).c_str());
      }

      http.end();
      
    } else {
      Serial.println("[API Task] Wi-Fi terputus. Mencoba konek ulang...");
      WiFi.begin(ssid, password);
    }
    vTaskDelay(API_SEND_INTERVAL_MS / portTICK_PERIOD_MS); 
  }
}