#include <Arduino.h>
#include "Scheduling.h"
#include "RTC_Time.h"
#include <RTClib.h>
#include "MedicationManager.h"

const int numberOfMedications = 3;
const int numberOfSchedulesPerMedication = 3; //TODO: add a getter function inside MedicationManager, so only 1 value has to be changed if numberOfSchedulesPerMedication wants to be increase
static bool readyToDispense[numberOfMedications][numberOfSchedulesPerMedication] = {}; //to set true or false flags if scheduled time = current time or not

static int allowedDispensingPeriodAfterReady = 60; //number of minutes in which a medication will be ready to dispense by the user. 1 hour AFTER the scheduled time. (note: maybe make it 30 mins before and after instead??)

static CompletionDate lastCompletedDate[numberOfMedications][numberOfSchedulesPerMedication] = {}; //matrix to track if dose was already dispensed, DONT FLAG AS READY IF SCHEDULED DOSE WAS ALREADY DISPENSED TO USER

bool getReadyToDispenseStatus(int medNumber, int scheduleNumber){
  if(medNumber <1 || medNumber >3 || scheduleNumber <1 || scheduleNumber >3){
    return false;
  }

  return readyToDispense[medNumber- 1][scheduleNumber - 1];
}

void storeNewCompletedDate(int medNumber, int scheduleNumber, CompletionDate completedDateData){

  if(medNumber <1 || medNumber >3 || scheduleNumber <1 || scheduleNumber >3){
    return;
  }
  lastCompletedDate[medNumber-1][scheduleNumber-1] = completedDateData;
}


void updateScheduling(){

  DateTime currentTime = getCurrentTime();

  int currentWeekday = currentTime.dayOfTheWeek();  //returns 0 thru 6 for Sun to Sat
  int currentDay = currentTime.day();               //returns 1 thru 31
  int currentMonth = currentTime.month();           //returns 1 to 12
  int currentYear = currentTime.year();             //returns XXXX
  int currentHour = currentTime.hour();             //returns 0 to 23            NOTE: ENSURE THAT 24 HOUR TIME IS USED BEFORE SCHEDULED HOUR IS SAVED FROM USER INPUT, MUST CONVERT 12 HOUR TIME to 24 HOUR BEFORE SAVING VALUE --> aka if PM is selected, add 12 hours to hour variable
  int currentMinute = currentTime.minute();         //returns 0 to 59         

  for (int medCounter = 1; medCounter <= numberOfMedications; medCounter++){ //loop thru each of 3 med type
    
    MedicationData medication = getMedicationData(medCounter);
    

    for (int scheduleCounter = 0; scheduleCounter < numberOfSchedulesPerMedication; scheduleCounter++){ //loops thru each schedule within each med type
      
      int currentTimeMinutes = ((currentHour * 60) + currentMinute);
      int scheduledTimeMinutes = ((medication.schedules[scheduleCounter].hour * 60) + medication.schedules[scheduleCounter].minute);
      int minutesSinceScheduled = currentTimeMinutes - scheduledTimeMinutes;

      if (medication.schedules[scheduleCounter].enabled == false){ //CHECK IF schedule is enabled
        readyToDispense[medCounter-1][scheduleCounter] = false;
        continue;
      }
      else{
        if (medication.schedules[scheduleCounter].weekdays[currentWeekday] == false){ //check if dose is scheduled for same day of week as current weekday
          readyToDispense[medCounter-1][scheduleCounter] = false;
          continue;

        }
        else{
          if (minutesSinceScheduled >= 0 && minutesSinceScheduled < allowedDispensingPeriodAfterReady ){ //check if dose is within 1 hour window of scheduled time (STARTS AFTER THE SCHEDULE TIME)
          
            int lastCompletedDayOfCurrentEvaluatedSchedule = lastCompletedDate[medCounter-1][scheduleCounter].day;
            int lastCompletedMonthOfCurrentEvaluatedSchedule = lastCompletedDate[medCounter-1][scheduleCounter].month;
            int lastCompletedYearOfCurrentEvaluatedSchedule = lastCompletedDate[medCounter-1][scheduleCounter].year;

            if ((lastCompletedDayOfCurrentEvaluatedSchedule != currentDay) || (lastCompletedMonthOfCurrentEvaluatedSchedule != currentMonth) || (lastCompletedYearOfCurrentEvaluatedSchedule != currentYear)){   //if any of the current date values differ from last completed date values then current date is NOT the same as l;ast completed date, thus a dose can be dispensed 

              readyToDispense[medCounter-1][scheduleCounter] = true;
              continue;
            }
            else {

              readyToDispense[medCounter-1][scheduleCounter] = false;
              continue;
            }
          }
          else{

            readyToDispense[medCounter - 1][scheduleCounter] = false;
            continue;
          }
        }      
      }
    }
  }
}








