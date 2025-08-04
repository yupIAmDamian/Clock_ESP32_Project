#include "current_time.h"
#include "website.h"
#include "constants.h"

void setup() {
 Serial.begin(115200);
 currentTimeSetup( ssid, password);
 websiteSetup( ssid, password);
}

void loop() {
  currentTimeLoop();
  websiteLoop();

}
