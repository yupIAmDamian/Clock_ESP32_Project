#include <WiFi.h>
#include "time.h"
#include "esp_sntp.h"
#include "timer.h"

const char *ntpServer1 = "pool.ntp.org";
const char *ntpServer2 = "time.nist.gov";
const long gmtOffset_sec = 2*3600;
const int daylightOffset_sec = 2*3600;
long timezone = -1; 
byte daysavetime = 1;

const char* time_zone =  "CET-1CEST-2,M3.5.0,M10.5.0/3";;    // Timezone for Slovakia with DST
//idk why its not working



void showLocalTime() {
  struct tm timeinfo;
  if (!getLocalTime(&timeinfo)) {
    Serial.println("No time available (yet)");
    return;
  }
  int hours = timeinfo.tm_hour;
  int minutes = timeinfo.tm_min;

  changeTime(hours, minutes);
}

// Callback function (gets called when time adjusts via NTP)
void timeavailable(struct timeval *t) {
  Serial.println("Got time adjustment from NTP!");
}

void currentTimeSetup(const char* ssid, const char* password) {
  pinSetup();
  Serial.begin(115200);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println(" CONNECTED");
  
  configTzTime(time_zone, ntpServer1, ntpServer2);
  Serial.println("Waiting for NTP time sync...");
  while (!time(nullptr)) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nTime synced.");

  // Optional: a callback when NTP sync happens
  sntp_set_time_sync_notification_cb(timeavailable);
}

void currentTimeLoop() {
  delay(1000);
  unsigned long start = millis();
  while (millis() - start < 5000) {
      showLocalTime();
  }
}