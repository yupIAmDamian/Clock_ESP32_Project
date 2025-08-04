#include "helper.h"
#include <WebServer.h>
#include <Arduino.h>
#include <ArduinoJson.h>
#include <vector>

using namespace std;


AlarmsSet recieveAlarmJson(String body){
  JsonDocument doc;
  deserializeJson(doc, body);
  Serial.println(body);
  bool checked = doc["checked"] == 1? true : false;
  AlarmsSet alarm = {
    doc["id"],
    doc["timeValue"],
    doc["alarmName"],
    checked
  };

  return alarm;
}

String sendAlarmJson(AlarmsSet alarm) {
    JsonDocument doc;

    doc["id"] = alarm.id;
    doc["timeValue"] = alarm.timeValue;
    doc["alarmName"] = alarm.alarmName;
    doc["checked"]   = alarm.checked;      

    String output;
    serializeJson(doc, output);  
    return output;
}
