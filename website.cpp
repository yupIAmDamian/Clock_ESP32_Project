#include <WiFi.h>
#include <WebServer.h>
#include <pgmspace.h>
#include <vector>
#include <ESPmDNS.h>
#include "helper.h"
#include "pages.h"

using namespace std;

const int ALARM_PIN = 16;
const int BUTTON_PIN = 17;

int currentState;

WebServer server(80);

const char* domain = "alarm";
// ——————— In‑RAM list of active alarms (“HH:MM”) ———————
vector<AlarmsSet> completeAlarms;

bool handleInvalidState(){
  if (server.method() != HTTP_POST) {
    server.send(405, "text/plain", "Method Not Allowed");
    return true;
  }

  if (server.hasArg("plain") == false) {
    server.send(400, "text/plain", "Body not received");
    return true;
  }
  return false;
}

String lastBuzzed = "";

void handleRoot() {
  server.send_P(200, "text/html; charset=utf-8", PAGE_HTML);
}

void handleCreate(){
  if(handleInvalidState()){
    return;
  }
  AlarmsSet alarm = recieveAlarmJson(server.arg("plain"));
  completeAlarms.insert(completeAlarms.end(), alarm);
  Serial.println(completeAlarms.size());
  for (int i = 0; i<completeAlarms.size();i++) {
    Serial.println(
      String(completeAlarms[i].id) + "/" +
      completeAlarms[i].alarmName + "/" +
      String(completeAlarms[i].timeValue)
    ); 
  }
  server.send(200, "application/json", "{\"status\":\"received\"}");
}

void handleCheck(){
  if(handleInvalidState()){
    return;
  }
  AlarmsSet alarm = recieveAlarmJson(server.arg("plain"));
  completeAlarms[find_if(completeAlarms.begin(), completeAlarms.end(),
    [&alarm](const AlarmsSet& a) {
      return a.id == alarm.id;
    }) - completeAlarms.begin()].checked = alarm.checked;
  // musia byt premenene inak budu hadzat extremne blbosti
  for (int i = 0; i<completeAlarms.size();i++) {
    Serial.println(completeAlarms[i].id + "/"+ completeAlarms[i].alarmName  + "/"+ completeAlarms[i].timeValue);
  }
  server.send(200, "application/json", "{\"status\":\"received\"}");
}

void handleDelete() {
  if(handleInvalidState()){
    return;
  }

  AlarmsSet alarm = recieveAlarmJson(server.arg("plain"));

  Serial.println(alarm.checked + "/"+ alarm.alarmName  + "/"+ alarm.timeValue);
  completeAlarms.erase(remove_if(completeAlarms.begin(), completeAlarms.end(),
    [&alarm](const AlarmsSet& a) {
      return a.id == alarm.id;
    }), completeAlarms.end());
  Serial.println(completeAlarms.size());
  for (int i = 0; i<completeAlarms.size();i++) {
    Serial.println(completeAlarms[i].id);
  }
  server.send(200, "application/json", "{\"status\":\"received\"}");
}

void handleUpdate() {
  if(handleInvalidState()){
    return;
  }

  AlarmsSet alarm = recieveAlarmJson(server.arg("plain"));
  completeAlarms[find_if(completeAlarms.begin(), completeAlarms.end(),
    [&alarm](const AlarmsSet& a) {
      return a.id == alarm.id;
    }) - completeAlarms.begin()] = alarm;

  for (int i = 0; i<completeAlarms.size();i++) {
    Serial.println(completeAlarms[i].id + "/"+ completeAlarms[i].alarmName  + "/"+ completeAlarms[i].timeValue);
  }
  
  server.send(200, "application/json", "{\"status\":\"received\"}");
}

void loadAlarms(){
  //make separate function for this 
   String jsonPayLoad =  "[";
  for (int i = 0; i<completeAlarms.size();i++) {
    jsonPayLoad += sendAlarmJson(completeAlarms[i]);
    if(i+1 != completeAlarms.size()){
      jsonPayLoad += ",";
    }
  }
  jsonPayLoad += "]";

  server.send(200,  "application/json", jsonPayLoad);
}

void websiteSetup(const char* ssid, const char*password) {
  pinMode(ALARM_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  digitalWrite(ALARM_PIN, LOW);

  // Connect to Wi‑Fi
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConnected! IP=" + WiFi.localIP().toString());

  if(!MDNS.begin(domain)){
    Serial.println("Error setting up MDNS responder!");
    while(1){
      delay(1000);
    }
  }
  Serial.println("mDNS respondes has started");

  server.on("/",HTTP_GET,  handleRoot); 
  server.on("/alarm/loadAlarms", HTTP_GET,  loadAlarms);
  server.on("/alarm/create",HTTP_POST,  handleCreate);
  server.on("/alarm/check", HTTP_POST, handleCheck);
  server.on("/alarm/delete",   HTTP_POST,  handleDelete);
  server.on("/alarm/update", HTTP_POST,  handleUpdate);
  server.begin();
}

void websiteLoop() {
  server.handleClient();

  // Get current local time
  time_t now = time(nullptr);
  struct tm tm;
  localtime_r(&now, &tm);
  char buf[6];
  snprintf(buf, sizeof(buf), "%02d:%02d", tm.tm_hour, tm.tm_min);
  String currentHM = String(buf);

  // Convert current time to format matching timeValue (HHMM as int)
  unsigned short int currentTimeValue = tm.tm_hour * 100 + tm.tm_min;
  
  // Only buzz once per minute per alarm
  if (currentHM != lastBuzzed) {
    for (auto &alarm : completeAlarms) {
      if (alarm.checked && alarm.timeValue == currentTimeValue) {
        Serial.println("Buzzing at " + currentHM + " for alarm: " + alarm.alarmName);
        digitalWrite(ALARM_PIN, HIGH);
        unsigned long start = millis();

        while (millis() - start < 10000) {
          int currentState = digitalRead(BUTTON_PIN);
          if (currentState == LOW) {
            digitalWrite(ALARM_PIN, LOW);
            break;
          }
        }

        Serial.println("Buzzing ended at " + currentHM);
        digitalWrite(ALARM_PIN, LOW);

        lastBuzzed = currentHM;
        break;
      }
    }
  }

  delay(1000);  
}


