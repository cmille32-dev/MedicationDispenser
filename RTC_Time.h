#ifndef RTCTIME_H
#define RTCTIME_H

#include <RTClib.h>


void initializeRTC();
void setCurrentTime(int userDefinedYear, int userDefinedMonth, int userDefinedDay, int userDefinedHour, int userDefinedMinute);
DateTime getCurrentTime();














#endif