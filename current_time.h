#ifndef CURRENT_TIME_H
#define CURRENT_TIME_H
#include <Arduino.h>

void showLocalTime();

void currentTimeSetup(const char* ssid,const  char*password);

void currentTimeLoop();

#endif