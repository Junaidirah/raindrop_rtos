#ifndef TIME_HANDLER_H
#define TIME_HANDLER_H

#include <Arduino.h>
#include <NTPClient.h>
#include <ESP32Time.h>

extern NTPClient ntp;
extern ESP32Time rtc;


void setupTime();
String get_date_time(int choose);
String get_precission_minute_second(int minute, int seconds);
String get_precission_second(int seconds);

#endif