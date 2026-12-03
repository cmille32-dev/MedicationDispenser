#include <Arduino.h>
#include "SessionController.h"
#include "DispenseController.h"
#include "MedicationManager.h"
#include "Scheduling.h"
#include "RTC_Time.h"


//PENDING IMPLEMENTAION
//this will be used for managing which medications need to be dispsned.
//checks med 1, 2 and 3, and will call on resetDispenseController for when another medication is needed (aka the state machine will loop thru again for another dispensing process)


static constexpr int numberOfMedications = 3;
static constexpr int numberOfSchedulesPerMedication = 3;
int medIndexCounter = 0;
int scheduleIndexCounter = 0;

bool dispensingStarted = false; //tracking variable to track if dispensing was already started, if so, no need to call on startDispensing() again. 

static SessionState currentSessionState = SessionState::IDLE;

SessionState getSessionState(){
  return currentSessionState;
}

void advanceToNextScheduleIndex(){
  if (medIndexCounter >= 0 && medIndexCounter < 3 && scheduleIndexCounter >= 0 && scheduleIndexCounter < 2){ //med counter can be 0,1, or 2, and if schdudle index counter is 0, or 1, then it can be incremented. once it reaches 3 tho, it must be reset and also increment med index counter
    scheduleIndexCounter++; 
  }
  else if (medIndexCounter >= 0 && medIndexCounter < 2 && scheduleIndexCounter >= 2){
    scheduleIndexCounter = 0;
    medIndexCounter++;
  }
  else if (medIndexCounter >= 2 && scheduleIndexCounter >= 2){
    scheduleIndexCounter = 0;
    medIndexCounter = 0;
    currentSessionState = SessionState::COMPLETE; //all indexing is done, go to completed state
  }
}

void startSessionController(){
  //call on this function when user Presses START button in UI to initiate dispensing
  if (currentSessionState == SessionState::IDLE){
    currentSessionState = SessionState::START;
  }
} 

void resetSessionController(){
  //call on this function when user clicks OKAY button in UI after ALL dispensing has finished
  if (currentSessionState == SessionState::COMPLETE){
    currentSessionState = SessionState::IDLE;
  }
}



void updateSessionController(){

  switch (currentSessionState){

    case SessionState::IDLE:{
      
      //wait for user to click START button within DispenseScreen of UI, when clicked transition to START state






    break;
    }
    case SessionState::START:{

      if (medIndexCounter <0 || medIndexCounter > 2 || scheduleIndexCounter < 0 || scheduleIndexCounter > 2){
        Serial.println("invalid index counter numbers");
        currentSessionState = SessionState::ERROR;
      }

      else {
        if (getReadyToDispenseStatus(medIndexCounter + 1, scheduleIndexCounter + 1)){ //med must be ready in order to be dispensed
          currentSessionState = SessionState::DISPENSING;
        }
        else {
          advanceToNextScheduleIndex();
        }
      }
      
    break;
    }
    case SessionState::DISPENSING:{

      if (dispensingStarted == false){
        
        MedicationData medication = getMedicationData(medIndexCounter + 1);

        if (startDispensing(medIndexCounter + 1, medication.schedules[scheduleIndexCounter].quantity) == true){
          dispensingStarted = true;
        }
        else{
          currentSessionState = SessionState::ERROR;
        }
      }
      else{
        DispenseState activeDispenseState = getDispenseState();
        if (activeDispenseState == DispenseState::COMPLETE){

          if (getDispenseError() == DispenseError::NONE){

            int medNumber = medIndexCounter + 1;
            int scheduleNumber = scheduleIndexCounter + 1;


            //medication data for completed dose
            MedicationData medication = getMedicationData(medNumber);
            int qtyDispensed = medication.schedules[scheduleIndexCounter].quantity;

            //get current time of dispensing event

            DateTime currentTime = getCurrentTime();

            CompletionDate completedDate;

            completedDate.day = currentTime.day();
            completedDate.month = currentTime.month();
            completedDate.year = currentTime.year();

            
            //sets commpleted date upon successful dispensing 
            storeNewCompletedDate(medIndexCounter+1, scheduleIndexCounter+1, completedDate);

            //update pill count after successful dispensing

            medication.pillCount = medication.pillCount - qtyDispensed;

            //store new med data
            storeMedicationData(medNumber, medication);
          }

          
          advanceToNextScheduleIndex();
          dispensingStarted = false;
          resetDispenseController();

          if (currentSessionState != SessionState::COMPLETE){
            currentSessionState = SessionState::START;

          }
        }
      }
    break;
    }
    case SessionState::COMPLETE:{
      //wait for user to press Okay button in UI after all dispensings have been completed, then return to IDLE waiting for new dispense request

      //reset vairables
      dispensingStarted = false;
      medIndexCounter = 0;
      scheduleIndexCounter = 0;
      
      
    break;
    }
    case SessionState::ERROR:{
      
    break;
    }
  }
}