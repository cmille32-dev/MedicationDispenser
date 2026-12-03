#include <Arduino.h>
#include <RTClib.h>
#include "RTC_Time.h"

static RTC_DS3231 rtc;

void initializeRTC(){
  
  if (rtc.begin() == false){
    Serial.println("RTC not found");
  }
}

void setCurrentTime(int userDefinedYear, int userDefinedMonth, int userDefinedDay, int userDefinedHour, int userDefinedMinute){  //(NEED TO CALL ON THIS FUNCTION AFTER USER CLICKS SAVE CHANGES INSIDE UI)
  if (userDefinedYear < 2026 || userDefinedMonth<1 || userDefinedMonth >12 || userDefinedDay < 1 || userDefinedDay >31 || userDefinedHour <0 || userDefinedHour > 23 || userDefinedMinute < 0 || userDefinedMinute > 59){
    Serial.println("invalid date and time provide");
  }
  else{
    rtc.adjust(DateTime(userDefinedYear, userDefinedMonth, userDefinedDay, userDefinedHour, userDefinedMinute));                  //DateTime object using user set time and date values
  }
}


DateTime getCurrentTime(){
  DateTime currentTime = rtc.now();
  return currentTime;
}

