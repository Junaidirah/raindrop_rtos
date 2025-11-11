#ifndef RAINDROP_SENSOR_H
#define RAINDROP_SENSOR_H

#include <Arduino.h>


void setupRaindrop();
void taskReadRaindrop(void *parameter);

#endif