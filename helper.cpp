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


String buildAlarmsJson(const vector<AlarmsSet>& completeAlarms) {
    String jsonPayload = "[";
    for (size_t i = 0; i < completeAlarms.size(); ++i) {
        jsonPayload += sendAlarmJson(completeAlarms[i]);
        if (i + 1 < completeAlarms.size()) {
            jsonPayload += ",";
        }
    }
    jsonPayload += "]";
    return jsonPayload;
}

void printAlarms(const vector<AlarmsSet>& completeAlarms){
    Serial.println("Alarms length: " + String(completeAlarms.size()));

    for (int i = 0; i<completeAlarms.size();i++) {
      Serial.println(
        String(completeAlarms[i].id) + "/" +
        completeAlarms[i].alarmName + "/" +
        String(completeAlarms[i].timeValue)
      ); 
    }
}