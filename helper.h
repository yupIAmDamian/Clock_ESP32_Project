#ifndef STORAGE_H
#define STORAGE_H
#include <Arduino.h>
#include <vector>
using namespace std;


struct AlarmsSet {
  unsigned short int id;
  unsigned short int timeValue;
  String  alarmName;
  bool checked;
};

AlarmsSet recieveAlarmJson(String body);

String  sendAlarmJson(AlarmsSet alarm);

String buildAlarmsJson(const vector<AlarmsSet>& completeAlarms);

void printAlarms(const vector<AlarmsSet>& completeAlarms);

#endif 