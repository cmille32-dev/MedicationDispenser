#include "UserInterfaceToSystemConnection.h"
#include "src/ui/ui.h"
#include "Scheduling.h"
#include "SessionController.h"
#include "DispenseController.h"
#include "MedicationManager.h"
#include "RTC_Time.h"
#include "CalibrationController.h"
#include "Security.h"
#include "DeviceLock.h"
#include <Arduino.h>

void handleStartDispensing(){ //startDispensingButtonClicked 

  if (checkAndResetDispenseAuthorization() == true){

    startSessionController();

  }
}

void handleUserAcknowledgeError(){  //acknowledgeErrorButtonClicked

  acknowledgeDispenseError();

}

void handleEndDispensing(){ //returnHomeButtonClicked

  resetSessionController(); //puts session controller back in idle
}



void handleSaveDateTime(){  //TO DO:  maybe make values of dropdown change with current time? RTC.now(), but really only needed when user opens DateAndTime screen

  //date variables
  int userSelectedDay = lv_dropdown_get_selected(ui_DayDropdown) + 1; //returns index + 1, so Day 1 is 0 + 1 = 1, Day 31 is 30 + 1 = 31,       so from 1 to 31
  int userSelectedMonth = lv_dropdown_get_selected(ui_MonthDropdown) + 1; //returns index + 1, so Jan is 0 + 1 = 1, Dec is 11 + 1 = 12,       so from 1 to 12
  int userSelectedYear   = lv_dropdown_get_selected(ui_YearDropdown) + 2026; //returns index + 1, so 2026 is 0 + 2026,, 2027 = 2026 + 1 and so on
  
  
  //time variables

  int userSelectedAMorPM = lv_dropdown_get_selected(ui_AMorPMDropdown); //0 = AM, 1 = PM
  int userSelectedHour = lv_dropdown_get_selected(ui_HourDropdown) + 1; //returns index + 1, so hour 1 is 0 + 1 = 1, and hour 12 is 11 + 1 = 12
  int userSelectedMinute = lv_dropdown_get_selected(ui_MinuteDropdown) * 5; //dropdown is in increments of 5, not 1 

  int hour = userSelectedHour;
  
  if (userSelectedAMorPM == 0 && hour == 12){ //12am = 00 is 24 hr time
    hour = 0;
  }
  else if (userSelectedAMorPM == 1 && hour >= 1 && hour < 12){
    hour = hour + 12;    //1pm is 13, and 11pm is 23 in 24hr time
  }

  setCurrentTime(userSelectedYear, userSelectedMonth, userSelectedDay, hour, userSelectedMinute);
}


void handleSaveScheduleData(){

  //med and schedule number
  int selectedMedNumber =  lv_dropdown_get_selected(ui_MedicationNumberDropdownModifyScheduleScreen) + 1; // returns index + 1, so med 1 = 0 + 1 = 1, and so on
  int selectedScheduleNumber = lv_dropdown_get_selected(ui_ScheduleNumberDropdownModifyScheduleScreen); // returns index, so schedule 1 = 0, schedule 2 = index 1 and so on

  //time details
  int selectedScheduleMinute = lv_dropdown_get_selected(ui_MinuteDropdownModifyScheduleScreen) * 5; //minute in dropdowns in increments of 5
  int selectedScheduleAMorPM = lv_dropdown_get_selected(ui_AMorPMDropdownModifyScheduleScreen); //0 = AM, 1 = PM
  int selectedScheduleQuantity = lv_dropdown_get_selected(ui_QuantityDropdownModifyScheduleScreen) + 1; ////returns index + 1, so 1 pill is 0 + 1 = 1, and 9 pills is 8 + 1 = 9
  int selectedScheduleHour = lv_dropdown_get_selected(ui_HourDropdownModifyScheduleScreen) + 1; //returns index + 1, so hour 1 is 0 + 1 = 1, and hour 12 is 11 + 1 = 12

  int hour = selectedScheduleHour;
  
  if (selectedScheduleAMorPM == 0 && hour == 12){ //12am = 00 is 24 hr time
    hour = 0;
  }
  else if (selectedScheduleAMorPM == 1 && hour >= 1 && hour < 12){
    hour = hour + 12;    //1pm is 13, and 11pm is 23 in 24hr time
  }


  //weekday values: not pressed = false, pressed button = true, true means schedule is selected for that day, false means user will not take medication that day
  bool sunday = lv_obj_has_state(ui_WeekdaySunButtonModifyScheduleScreen, LV_STATE_CHECKED);     
  bool monday = lv_obj_has_state(ui_WeekdayMonButtonModifyScheduleScreen, LV_STATE_CHECKED);
  bool tuesday = lv_obj_has_state(ui_WeekdayTueButtonModifyScheduleScreen, LV_STATE_CHECKED);
  bool wednesday = lv_obj_has_state(ui_WeekdayWedButtonModifyScheduleScreen, LV_STATE_CHECKED);
  bool thursday = lv_obj_has_state(ui_WeekdayThurButtonModifyScheduleScreen, LV_STATE_CHECKED);
  bool friday = lv_obj_has_state(ui_WeekdayFriButtonModifyScheduleScreen, LV_STATE_CHECKED);
  bool saturday = lv_obj_has_state(ui_WeekdaySatButtonModifyScheduleScreen, LV_STATE_CHECKED);



  MedicationData medication = getMedicationData(selectedMedNumber);

  medication.schedules[selectedScheduleNumber].quantity = selectedScheduleQuantity;
  medication.schedules[selectedScheduleNumber].hour = hour;
  medication.schedules[selectedScheduleNumber].minute = selectedScheduleMinute;

  //set weekday values inside of copy
  medication.schedules[selectedScheduleNumber].weekdays[0] = sunday;
  medication.schedules[selectedScheduleNumber].weekdays[1] = monday;
  medication.schedules[selectedScheduleNumber].weekdays[2] = tuesday;
  medication.schedules[selectedScheduleNumber].weekdays[3] = wednesday;
  medication.schedules[selectedScheduleNumber].weekdays[4] = thursday;
  medication.schedules[selectedScheduleNumber].weekdays[5] = friday;
  medication.schedules[selectedScheduleNumber].weekdays[6] = saturday;
  
  //store copy to medication data array
  storeMedicationData(selectedMedNumber, medication);
}


void handleMedicationNameSave(int medNumber){

  MedicationData medication = getMedicationData(medNumber);


  //grab med name from user entered text area

  String enteredName;

  if (medNumber == 1){
    enteredName = lv_textarea_get_text(ui_MedicationNameTextAreaMedication1Screen);
  }
  else if (medNumber == 2){
    enteredName = lv_textarea_get_text(ui_MedicationNameTextAreaMedication2Screen);
  }
  else if (medNumber == 3){
    enteredName = lv_textarea_get_text(ui_MedicationNameTextAreaMedication3Screen);
  }
  

  medication.medicationName = enteredName;
  storeMedicationData(medNumber, medication);

}

void handleAdjustMedicationPillCount(int medNumber){

  MedicationData medication = getMedicationData(medNumber);
  
  int enteredPillCount;

  if (medNumber == 1){
    enteredPillCount = atoi(lv_textarea_get_text(ui_RefillQuantityTextAreaMedication1Screen));       //note  lv_textarea_get_text always returns text (string) and atoi() converts string to integer 
  }
  else if (medNumber == 2){
    enteredPillCount = atoi(lv_textarea_get_text(ui_RefillQuantityTextAreaMedication2Screen));
  }
  else if (medNumber == 3){
    enteredPillCount = atoi(lv_textarea_get_text(ui_RefillQuantityTextAreaMedication3Screen));
  }
 
  medication.pillCount = enteredPillCount; 

  //store new pill count
  storeMedicationData(medNumber, medication);

}


void handleMedStartCalibration(int medNumber){ 
  startCalibration(medNumber);
}

void handleMedContinueCalibration(){

  continueCalibration();

}

void handleEnableSchedules(int medNumber){

  if (medNumber < 1 || medNumber > 3){
    return;
  }

  MedicationData medication = getMedicationData(medNumber);

  if (medNumber == 1) {
    medication.schedules[0].enabled = lv_obj_has_state(ui_Medication1Schedule1EnableCheckbox, LV_STATE_CHECKED);  //note: lv_obj_has_state  returns a bool, so checked = true which means schedule enabled, unchecked = false which means schedule not enabled
    medication.schedules[1].enabled = lv_obj_has_state(ui_Medication1Schedule2EnableCheckbox, LV_STATE_CHECKED);
    medication.schedules[2].enabled = lv_obj_has_state(ui_Medication1Schedule3EnableCheckbox, LV_STATE_CHECKED);
  }
  else if(medNumber == 2){
    medication.schedules[0].enabled = lv_obj_has_state(ui_Medication2Schedule1EnableCheckbox, LV_STATE_CHECKED);  //note: lv_obj_has_state  returns a bool, so checked = true which means schedule enabled, unchecked = false which means schedule not enabled
    medication.schedules[1].enabled = lv_obj_has_state(ui_Medication2Schedule2EnableCheckbox, LV_STATE_CHECKED);
    medication.schedules[2].enabled = lv_obj_has_state(ui_Medication2Schedule3EnableCheckbox, LV_STATE_CHECKED);
  }
  else if(medNumber == 3){
    medication.schedules[0].enabled = lv_obj_has_state(ui_Medication3Schedule1EnableCheckbox, LV_STATE_CHECKED);  //note: lv_obj_has_state  returns a bool, so checked = true which means schedule enabled, unchecked = false which means schedule not enabled
    medication.schedules[1].enabled = lv_obj_has_state(ui_Medication3Schedule2EnableCheckbox, LV_STATE_CHECKED);
    medication.schedules[2].enabled = lv_obj_has_state(ui_Medication3Schedule3EnableCheckbox, LV_STATE_CHECKED);
  }
  

  //store updated schedule values
  storeMedicationData(medNumber, medication);
}

void handleUserPincodeSubmission(){
  String userEnteredPincode = lv_textarea_get_text(ui_UniversalPincodeTextArea);

  bool success = submitPincode(userEnteredPincode);

  lv_textarea_set_text(ui_UniversalPincodeTextArea, ""); //clears text area after using value

  if (success == true){

    SecurityRequestType requestType = getSecurityRequestType();

    if (requestType == SecurityRequestType::DISPENSE_REQUEST){
      resetSecurityState();
      lv_screen_load(ui_DispensingStatusScreen);

    }
    else if (requestType == SecurityRequestType::CHANGE_PIN || requestType == SecurityRequestType::INITIAL_SETUP){
      resetSecurityState();
      lv_screen_load(ui_SecuritySettingsScreen);

    }
    else if (requestType == SecurityRequestType::UNLOCK_LID){

      resetSecurityState();
      unlockDeviceLid();
      lv_screen_load(ui_SecuritySettingsScreen);

    }
  }
}

void handleDispensingAuthentication(){

  dispensingRequestAuthentication();

}


void handleUnlockDeviceLid(){

  deviceLidUnlockRequestAuthentication();

}

void handleSetupOrChangePincode(){
  
  pincodeChangeOrSetupRequestAuthentication();

}

void handleClearMedicationData(int medNumber){

  if (medNumber < 1 || medNumber > 3){
    return;
  }

  storeMedicationData(medNumber, MedicationData{});     //MedicatioData{} is an emopty MedicationData struct
}

void handleCancelCalibration(){

  cancelCalibration();

}

void handleCancelPinEntry(){

  resetSecurityState();

}

String getWeekDayLabelString(const bool weekdays[7]){

  static const String days[7] = {"Sun", "Mon", "Tues", "Wed", "Thur", "Fri", "Sat"};

  String result = "";

  for (int i = 0; i < 7; i++){

    if (weekdays[i] == true){

      if (result.length() > 0){

        result = result + ", ";

      }

      result = result + days[i];
    }
  }

  if (result.length() == 0){
    return "None";

  }

  return result;
}





void updateUI(){ //ONLY NECESSARY TO UPDATE SCREEN IF IT IS ACTIVE SCREEN
  lv_obj_t * activeUIScreen = lv_screen_active(); //grabs current screen


  //grab current time to update on screens
  DateTime currentTime = getCurrentTime();

  int currentMinute = currentTime.minute(); //return 0 to 59
  int currentHour = currentTime.hour(); //returns 0 to 23 for 24hr time, must convert to 12HR
  int currentHour12Hour = currentHour;
  String currentAMorPM;

  if (currentHour >= 0 && currentHour <= 11){
    currentAMorPM = "AM";
  }

  if (currentHour >= 12 && currentHour <= 23){
    currentAMorPM = "PM";
  }
  if(currentHour == 0){
    currentHour12Hour = 12;
  }
  if (currentHour >= 13 && currentHour <= 23){
    currentHour12Hour = currentHour12Hour - 12;
  }

  int currentDay = currentTime.day();  //returns 1 to 31
  int currentMonth = currentTime.month(); //returns 1 to 12
  int currentYear = currentTime.year(); //returns XXXX
  int currentDayOfWeek = currentTime.dayOfTheWeek(); //returns 0 to 6 for Sun (0) to Sat (6)

  String currentDayOfWeekString;

  if (currentDayOfWeek == 0){
    currentDayOfWeekString = "Sun";
  }
  else if (currentDayOfWeek == 1){
    currentDayOfWeekString = "Mon";
  }
   else if (currentDayOfWeek == 2){
    currentDayOfWeekString = "Tue";
  }
   else if (currentDayOfWeek == 3){
    currentDayOfWeekString = "Wed";
  }
   else if (currentDayOfWeek == 4){
    currentDayOfWeekString = "Thur";
  }
   else if (currentDayOfWeek == 5){
    currentDayOfWeekString = "Fri";
  }
   else if (currentDayOfWeek == 6){
    currentDayOfWeekString = "Sat";
  }




  if (activeUIScreen == ui_HomeScreen){

    //updates header text labels
    //update wifi label



    //update date label
    lv_label_set_text_fmt(ui_DateLabelHomeScreen, "%s %02d/%02d/%04d", currentDayOfWeekString.c_str(), currentMonth, currentDay, currentYear);

    //update time label
    lv_label_set_text_fmt(ui_ClockLabelHomeScreen,"%d:%02d %s", currentHour12Hour, currentMinute, currentAMorPM.c_str());





  }

  if (activeUIScreen == ui_DispenseMedicationScreen){


    //updates header text labels
    //update wifi label



    //update date label
    lv_label_set_text_fmt(ui_DateLabelDispenseMedicationScreen, "%s %02d/%02d/%04d", currentDayOfWeekString.c_str(), currentMonth, currentDay, currentYear);

    //update time label
    lv_label_set_text_fmt(ui_ClockLabelDispenseMedicationScreen,"%d:%02d %s", currentHour12Hour, currentMinute, currentAMorPM.c_str());

    //update status of medications, remains disabled if not ready, but if ready, 
    //list of medications to dispense in UI DispenseMedicationScreen
    //enables when ready
    //disables when not ready
    //med 1 sched 1
    if (ui_DispenseMedication1Schedule1Button != NULL){ //verifies it is a valid object inside of memory (IF OBJECT IS NOT VALID IN MEMORY COULD CRASH esp32 trying to modify it)
      if (getReadyToDispenseStatus(1,1) == true){
        lv_obj_remove_state(ui_DispenseMedication1Schedule1Button, LV_STATE_DISABLED);
      }
      else {
        lv_obj_add_state(ui_DispenseMedication1Schedule1Button, LV_STATE_DISABLED);
      }
    }

      //med 1 sched 2
    if (ui_DispenseMedication1Schedule2Button != NULL){ //verifies it is a valid object inside of memory (IF OBJECT IS NOT VALID IN MEMORY COULD CRASH esp32 trying to modify it)
      if (getReadyToDispenseStatus(1,2) == true){
        lv_obj_remove_state(ui_DispenseMedication1Schedule2Button, LV_STATE_DISABLED);
      }
      else {
        lv_obj_add_state(ui_DispenseMedication1Schedule2Button, LV_STATE_DISABLED);
      }
    }

      //med 1 sched 3
    if (ui_DispenseMedication1Schedule3Button != NULL){ //verifies it is a valid object inside of memory (IF OBJECT IS NOT VALID IN MEMORY COULD CRASH esp32 trying to modify it)
      if (getReadyToDispenseStatus(1,3) == true){
        lv_obj_remove_state(ui_DispenseMedication1Schedule3Button, LV_STATE_DISABLED);
      }
      else {
        lv_obj_add_state(ui_DispenseMedication1Schedule3Button, LV_STATE_DISABLED);
      }
    }

    //med 2 sched 1
    if (ui_DispenseMedication2Schedule1Button != NULL){ //verifies it is a valid object inside of memory (IF OBJECT IS NOT VALID IN MEMORY COULD CRASH esp32 trying to modify it)
      if (getReadyToDispenseStatus(2,1) == true){
        lv_obj_remove_state(ui_DispenseMedication2Schedule1Button, LV_STATE_DISABLED);
      }
      else {
        lv_obj_add_state(ui_DispenseMedication2Schedule1Button, LV_STATE_DISABLED);
      }
    }

      //med 2 sched 2
    if (ui_DispenseMedication2Schedule2Button != NULL){ //verifies it is a valid object inside of memory (IF OBJECT IS NOT VALID IN MEMORY COULD CRASH esp32 trying to modify it)
      if (getReadyToDispenseStatus(2,2) == true){
        lv_obj_remove_state(ui_DispenseMedication2Schedule2Button, LV_STATE_DISABLED);
      }
      else {
        lv_obj_add_state(ui_DispenseMedication2Schedule2Button, LV_STATE_DISABLED);
      }
    }

    //med 2 sched 3
    if (ui_DispenseMedication2Schedule3Button != NULL){ //verifies it is a valid object inside of memory (IF OBJECT IS NOT VALID IN MEMORY COULD CRASH esp32 trying to modify it)
      if (getReadyToDispenseStatus(2,3) == true){
        lv_obj_remove_state(ui_DispenseMedication2Schedule3Button, LV_STATE_DISABLED);
      }
      else {
        lv_obj_add_state(ui_DispenseMedication2Schedule3Button, LV_STATE_DISABLED);
      }
    }

      //med 3 sched 1
    if (ui_DispenseMedication3Schedule1Button != NULL){ //verifies it is a valid object inside of memory (IF OBJECT IS NOT VALID IN MEMORY COULD CRASH esp32 trying to modify it)
      if (getReadyToDispenseStatus(3,1) == true){
        lv_obj_remove_state(ui_DispenseMedication3Schedule1Button, LV_STATE_DISABLED);
      }
      else {
        lv_obj_add_state(ui_DispenseMedication3Schedule1Button, LV_STATE_DISABLED);
      }
    }

      //med 3 sched 2
    if (ui_DispenseMedication3Schedule2Button != NULL){ //verifies it is a valid object inside of memory (IF OBJECT IS NOT VALID IN MEMORY COULD CRASH esp32 trying to modify it)
      if (getReadyToDispenseStatus(3,2) == true){
        lv_obj_remove_state(ui_DispenseMedication3Schedule2Button, LV_STATE_DISABLED);
      }
      else {
        lv_obj_add_state(ui_DispenseMedication3Schedule2Button, LV_STATE_DISABLED);
      }
    }

      //med 3 sched 3
    if (ui_DispenseMedication3Schedule3Button != NULL){ //verifies it is a valid object inside of memory (IF OBJECT IS NOT VALID IN MEMORY COULD CRASH esp32 trying to modify it)
      if (getReadyToDispenseStatus(3,3) == true){
        lv_obj_remove_state(ui_DispenseMedication3Schedule3Button, LV_STATE_DISABLED);
      }
      else {
        lv_obj_add_state(ui_DispenseMedication3Schedule3Button, LV_STATE_DISABLED);
      }
    }



  }

  if (activeUIScreen == ui_DispensingStatusScreen){

    //updates header text labels
    //update wifi label



    //update date label
    lv_label_set_text_fmt(ui_DateLabelDispensingStatusScreen, "%s %02d/%02d/%04d", currentDayOfWeekString.c_str(), currentMonth, currentDay, currentYear);

    //update time label
    lv_label_set_text_fmt(ui_ClockLabelDispensingStatusScreen, "%d:%02d %s", currentHour12Hour, currentMinute, currentAMorPM.c_str());



    

    //update text/buttons on DispensingStatusScreen         TODO: ui_DispensingMedicationInstructionLabel SHOULD DISPLAY WHAT THE CURRENT ERROR FLAG WAS, INSTEAD OF GENERAL ERROR MESSAGE, USE getDispenseError() and Set text accordingly

    DispenseState activeDispenseState = getDispenseState();
    SessionState activeSessionState = getSessionState();
    DispenseError activeDispenseError = getDispenseError();


    if (ui_DispensingMainStatusLabel != NULL && ui_DispensingMedicationInstructionLabel != NULL){

      if (activeSessionState == SessionState::IDLE){
        lv_label_set_text(ui_DispensingMainStatusLabel, "Ready to Dispense");
        lv_label_set_text(ui_DispensingMedicationInstructionLabel, "Ensure collection cup is empty and centered on weighing plate. Click START to begin.");

        //show start button
        if (ui_StartDispensingButtonDispensingStatusScreen !=NULL){
          lv_obj_remove_flag(ui_StartDispensingButtonDispensingStatusScreen, LV_OBJ_FLAG_HIDDEN);
        }

        //hide acnowledge error button
        if (ui_AcknowledgeErrorButtonDispensingStatusScreen !=NULL){
          lv_obj_add_flag(ui_AcknowledgeErrorButtonDispensingStatusScreen, LV_OBJ_FLAG_HIDDEN);
        }

        //hide return home button
        if (ui_DispensingReturnHomeButtonDispensingStatusScreen !=NULL){
          lv_obj_add_flag(ui_DispensingReturnHomeButtonDispensingStatusScreen, LV_OBJ_FLAG_HIDDEN);
        }


      }
      else if (activeSessionState == SessionState::COMPLETE){
        lv_label_set_text(ui_DispensingMainStatusLabel, "Dispensing Completed.");
        lv_label_set_text(ui_DispensingMedicationInstructionLabel, "");

        //hide start button
        if (ui_StartDispensingButtonDispensingStatusScreen !=NULL){
          lv_obj_add_flag(ui_StartDispensingButtonDispensingStatusScreen, LV_OBJ_FLAG_HIDDEN);
        }

        //hide acnowledge error button
        if (ui_AcknowledgeErrorButtonDispensingStatusScreen !=NULL){
          lv_obj_add_flag(ui_AcknowledgeErrorButtonDispensingStatusScreen, LV_OBJ_FLAG_HIDDEN);
        }

        //show return home button
        if (ui_DispensingReturnHomeButtonDispensingStatusScreen !=NULL){
          lv_obj_remove_flag(ui_DispensingReturnHomeButtonDispensingStatusScreen, LV_OBJ_FLAG_HIDDEN);
        }


      }
      else if (activeSessionState == SessionState::START){
        lv_label_set_text(ui_DispensingMainStatusLabel, "Preparing to dispense...");
        lv_label_set_text(ui_DispensingMedicationInstructionLabel, "");

        //hide start button
        if (ui_StartDispensingButtonDispensingStatusScreen !=NULL){
          lv_obj_add_flag(ui_StartDispensingButtonDispensingStatusScreen, LV_OBJ_FLAG_HIDDEN);
        }

        //hide acnowledge error button
        if (ui_AcknowledgeErrorButtonDispensingStatusScreen !=NULL){
          lv_obj_add_flag(ui_AcknowledgeErrorButtonDispensingStatusScreen, LV_OBJ_FLAG_HIDDEN);
        }
        //hide return home button
        if (ui_DispensingReturnHomeButtonDispensingStatusScreen !=NULL){
          lv_obj_add_flag(ui_DispensingReturnHomeButtonDispensingStatusScreen, LV_OBJ_FLAG_HIDDEN);
        }

      }
      else if (activeDispenseState == DispenseState::MEASURING_BASELINE){
        lv_label_set_text(ui_DispensingMainStatusLabel, "Preparing to dispense...");
        lv_label_set_text(ui_DispensingMedicationInstructionLabel, "Do not touch or move the cup.");

        //hide start button
        if (ui_StartDispensingButtonDispensingStatusScreen !=NULL){
          lv_obj_add_flag(ui_StartDispensingButtonDispensingStatusScreen, LV_OBJ_FLAG_HIDDEN);
        }

        //hide acnowledge error button
        if (ui_AcknowledgeErrorButtonDispensingStatusScreen !=NULL){
          lv_obj_add_flag(ui_AcknowledgeErrorButtonDispensingStatusScreen, LV_OBJ_FLAG_HIDDEN);
        }
        //hide return home button
        if (ui_DispensingReturnHomeButtonDispensingStatusScreen !=NULL){
          lv_obj_add_flag(ui_DispensingReturnHomeButtonDispensingStatusScreen, LV_OBJ_FLAG_HIDDEN);
        }

      }
      else if (activeDispenseState == DispenseState::DISPENSING){
        lv_label_set_text(ui_DispensingMainStatusLabel, "Dispensing Medication...");
        lv_label_set_text(ui_DispensingMedicationInstructionLabel, "Do not touch or move the cup.");

        //hide start button
        if (ui_StartDispensingButtonDispensingStatusScreen !=NULL){
          lv_obj_add_flag(ui_StartDispensingButtonDispensingStatusScreen, LV_OBJ_FLAG_HIDDEN);
        }

        //hide acnowledge error button
        if (ui_AcknowledgeErrorButtonDispensingStatusScreen !=NULL){
          lv_obj_add_flag(ui_AcknowledgeErrorButtonDispensingStatusScreen, LV_OBJ_FLAG_HIDDEN);
        }

        //hide return home button
        if (ui_DispensingReturnHomeButtonDispensingStatusScreen !=NULL){
          lv_obj_add_flag(ui_DispensingReturnHomeButtonDispensingStatusScreen, LV_OBJ_FLAG_HIDDEN);
        }
      }
      else if (activeDispenseState == DispenseState::VERIFYING_WEIGHT){
        lv_label_set_text(ui_DispensingMainStatusLabel, "Verifying Weight...");
        lv_label_set_text(ui_DispensingMedicationInstructionLabel, "Do not touch or move the cup.");

        //hide start button
        if (ui_StartDispensingButtonDispensingStatusScreen !=NULL){
          lv_obj_add_flag(ui_StartDispensingButtonDispensingStatusScreen, LV_OBJ_FLAG_HIDDEN);
        }
        
        //hide acnowledge error button
        if (ui_AcknowledgeErrorButtonDispensingStatusScreen !=NULL){
          lv_obj_add_flag(ui_AcknowledgeErrorButtonDispensingStatusScreen, LV_OBJ_FLAG_HIDDEN);
        }

        //hide return home button
        if (ui_DispensingReturnHomeButtonDispensingStatusScreen !=NULL){
          lv_obj_add_flag(ui_DispensingReturnHomeButtonDispensingStatusScreen, LV_OBJ_FLAG_HIDDEN);
        }
      }
      else if (activeDispenseState == DispenseState::ERROR){
        lv_label_set_text(ui_DispensingMainStatusLabel, "Action Required.");
        lv_label_set_text(ui_DispensingMedicationInstructionLabel, "Please remove medication and manually review.");

        //hide start button
        if (ui_StartDispensingButtonDispensingStatusScreen !=NULL){
          lv_obj_add_flag(ui_StartDispensingButtonDispensingStatusScreen, LV_OBJ_FLAG_HIDDEN);
        }
        
        //show ackowledge error button
        if (ui_AcknowledgeErrorButtonDispensingStatusScreen !=NULL){
          lv_obj_remove_flag(ui_AcknowledgeErrorButtonDispensingStatusScreen, LV_OBJ_FLAG_HIDDEN);
        }

        //hide return home button
        if (ui_DispensingReturnHomeButtonDispensingStatusScreen !=NULL){
          lv_obj_add_flag(ui_DispensingReturnHomeButtonDispensingStatusScreen, LV_OBJ_FLAG_HIDDEN);
        }
      } 
    }




  }

  if (activeUIScreen == ui_ManageMedicationScreen){

    MedicationData medication1Data = getMedicationData(1);
    MedicationData medication2Data = getMedicationData(2);
    MedicationData medication3Data = getMedicationData(3);

    //updates header text labels
    //update wifi label



    //update date label
    lv_label_set_text_fmt(ui_DateLabelManageMedicationScreen, "%s %02d/%02d/%04d", currentDayOfWeekString.c_str(), currentMonth, currentDay, currentYear);

    //update time label
    lv_label_set_text_fmt(ui_ClockLabelManageMedicationScreen, "%d:%02d %s", currentHour12Hour, currentMinute, currentAMorPM.c_str());

    //update medication 1 name here
     lv_label_set_text_fmt(ui_Medication1ButtonLabel, "Medication 1 - %s", medication1Data.medicationName.c_str());
    
    //update medication 2 name here
    lv_label_set_text_fmt(ui_Medication2ButtonLabel, "Medication 2 - %s", medication2Data.medicationName.c_str());

    //update medication 3 name here
    lv_label_set_text_fmt(ui_Medication3ButtonLabel, "Medication 3 - %s", medication3Data.medicationName.c_str());



  }

  if (activeUIScreen == ui_Medication1Screen){

    MedicationData medication1Data = getMedicationData(1);

    //updates header text labels
    //update wifi label



    //update date label
    lv_label_set_text_fmt(ui_DateLabelMedication1Screen, "%s %02d/%02d/%04d", currentDayOfWeekString.c_str(), currentMonth, currentDay, currentYear);

    //update time label
    lv_label_set_text_fmt(ui_ClockLabelMedication1Screen, "%d:%02d %s", currentHour12Hour, currentMinute, currentAMorPM.c_str());


    //ALL MED 1 DETAILS HERE
    //update medication 1 screen text boxes

    if (ui_Medication1Schedule1TimeLabel != NULL && ui_Medication1Schedule2TimeLabel != NULL && ui_Medication1Schedule3TimeLabel != NULL){

      

      //medication 1 schedule 1 details
      int medication1Schedule1Hour = medication1Data.schedules[0].hour;
      int medication1Schedule1HourIn12HourTime = medication1Schedule1Hour;
      int medication1Schedule1Minute = medication1Data.schedules[0].minute;

      String med1Schedule1AMorPM;

      if (medication1Schedule1HourIn12HourTime >= 0 && medication1Schedule1HourIn12HourTime <= 11){
        med1Schedule1AMorPM = "AM";
      }
      else {
        med1Schedule1AMorPM = "PM";

      }

      if (medication1Schedule1HourIn12HourTime == 0){

        medication1Schedule1HourIn12HourTime = 12; //12am
      }
      else if (medication1Schedule1HourIn12HourTime >= 13 && medication1Schedule1HourIn12HourTime <= 23){

        medication1Schedule1HourIn12HourTime = medication1Schedule1HourIn12HourTime - 12;
      }


      lv_label_set_text_fmt(ui_Medication1Schedule1TimeLabel, "%d:%02d %s", medication1Schedule1HourIn12HourTime, medication1Schedule1Minute, med1Schedule1AMorPM.c_str());   //lv_label_set_text_fmt for formatted string, %d:%02d %s, means displays hour as integer, displays minute using 2 digits, and AM/PM string, KEEP CONSISTENT FOR ALL LABELS
      //.c_str()  converts into c string (note: remember UI files are in C not C++)

      //medication1 schedule 2 details

      int medication1Schedule2Hour = medication1Data.schedules[1].hour;
      int medication1Schedule2HourIn12HourTime = medication1Schedule2Hour;
      int medication1Schedule2Minute = medication1Data.schedules[1].minute;

      String med1Schedule2AMorPM;

      if (medication1Schedule2HourIn12HourTime >= 0 && medication1Schedule2HourIn12HourTime <= 11){
        med1Schedule2AMorPM = "AM";
      }
      else {
        med1Schedule2AMorPM = "PM";

      }

      if (medication1Schedule2HourIn12HourTime == 0){

        medication1Schedule2HourIn12HourTime = 12; //12am
      }
      else if (medication1Schedule2HourIn12HourTime >= 13 && medication1Schedule2HourIn12HourTime <= 23){

        medication1Schedule2HourIn12HourTime = medication1Schedule2HourIn12HourTime - 12;
      }

      lv_label_set_text_fmt(ui_Medication1Schedule2TimeLabel, "%d:%02d %s", medication1Schedule2HourIn12HourTime, medication1Schedule2Minute, med1Schedule2AMorPM.c_str());   //lv_label_set_text_fmt for formatted string, %d:%02d %s, means displays hour as integer, displays minute using 2 digits, and AM/PM string, KEEP CONSISTENT FOR ALL LABELS
      //.c_str()  converts into c string (note: remember UI files are in C not C++)

      //medication1 schedule 3 details

      int medication1Schedule3Hour = medication1Data.schedules[2].hour;
      int medication1Schedule3HourIn12HourTime = medication1Schedule3Hour;
      int medication1Schedule3Minute = medication1Data.schedules[2].minute;

      String med1Schedule3AMorPM;

      if (medication1Schedule3HourIn12HourTime >= 0 && medication1Schedule3HourIn12HourTime <= 11){
        med1Schedule3AMorPM = "AM";
      }
      else {
        med1Schedule3AMorPM = "PM";

      }

      if (medication1Schedule3HourIn12HourTime == 0){

        medication1Schedule3HourIn12HourTime = 12; //12am
      }
      else if (medication1Schedule3HourIn12HourTime >= 13 && medication1Schedule3HourIn12HourTime <= 23){

        medication1Schedule3HourIn12HourTime = medication1Schedule3HourIn12HourTime - 12;
      }

      lv_label_set_text_fmt(ui_Medication1Schedule3TimeLabel, "%d:%02d %s", medication1Schedule3HourIn12HourTime, medication1Schedule3Minute, med1Schedule3AMorPM.c_str());   //lv_label_set_text_fmt for formatted string, %d:%02d %s, means displays hour as integer, displays minute using 2 digits, and AM/PM string, KEEP CONSISTENT FOR ALL LABELS
      //.c_str()  converts into c string (note: remember UI files are in C not C++)

      //set med 1 schedule QTY labels
      int med1Sched1QTY = medication1Data.schedules[0].quantity;
      int med1Sched2QTY = medication1Data.schedules[1].quantity;
      int med1Sched3QTY = medication1Data.schedules[2].quantity;

      lv_label_set_text_fmt(ui_Medication1Schedule1QTYLabel, "%d", med1Sched1QTY);
      lv_label_set_text_fmt(ui_Medication1Schedule2QTYLabel, "%d", med1Sched2QTY);
      lv_label_set_text_fmt(ui_Medication1Schedule3QTYLabel, "%d", med1Sched3QTY);


      //update med1 schedule Weekday label
      lv_label_set_text(ui_Medication1Schedule1WeekdaysLabel, getWeekDayLabelString(medication1Data.schedules[0].weekdays).c_str());
      lv_label_set_text(ui_Medication1Schedule2WeekdaysLabel, getWeekDayLabelString(medication1Data.schedules[1].weekdays).c_str());
      lv_label_set_text(ui_Medication1Schedule3WeekdaysLabel, getWeekDayLabelString(medication1Data.schedules[2].weekdays).c_str());







      //update medication1screen calibration status

      if (ui_CalibrationStatusMedication1Screen != NULL){ //shouldnt need this check if all screens are initialized from the start but keep just in case

        if (medication1Data.isCalibrated == true){

        lv_label_set_text(ui_CalibrationStatusMedication1Screen, "READY");

        }
        else{
        lv_label_set_text(ui_CalibrationStatusMedication1Screen, "NOT READY");

        }
      }


      //set med1 pill count
      if (ui_PillCountValueMedication1Screen != NULL){ //shouldnt need this check if all screens are initialized from the start but keep just in case

      lv_label_set_text_fmt(ui_PillCountValueMedication1Screen, "%d", medication1Data.pillCount);    //note "%d" displays integer value as a string

        
      }
    }


    //medication 1 calibration popup and instrucstions
    CalibrationState currentCalibrationState = getCalibrationState();

    if (currentCalibrationState == CalibrationState::READY){

      lv_obj_remove_flag(ui_CalibrationPopupCancelButtonMedication1Screen, LV_OBJ_FLAG_HIDDEN); // cancel button shown
      lv_obj_remove_flag(ui_CalibrationPopupContinueButtonMedication1Screen, LV_OBJ_FLAG_HIDDEN); // continue button shown
      lv_label_set_text(ui_CalibrationPopupStatusLabelMedication1Screen, "Ensure collection cup is empty and centered on weight plate. Press continue.");

    }
    else if(currentCalibrationState == CalibrationState::MEASURING_BASELINE){

      lv_obj_remove_flag(ui_CalibrationPopupCancelButtonMedication1Screen, LV_OBJ_FLAG_HIDDEN); // cancel button shown
      lv_obj_add_flag(ui_CalibrationPopupContinueButtonMedication1Screen, LV_OBJ_FLAG_HIDDEN); // continue button hidden
      lv_label_set_text(ui_CalibrationPopupStatusLabelMedication1Screen, "Measuring baseline. Please wait.");

    }
    else if(currentCalibrationState == CalibrationState::WAITING_FOR_PILLS){

      lv_obj_remove_flag(ui_CalibrationPopupCancelButtonMedication1Screen, LV_OBJ_FLAG_HIDDEN); // cancel button shown
      lv_obj_remove_flag(ui_CalibrationPopupContinueButtonMedication1Screen, LV_OBJ_FLAG_HIDDEN); // continue button shown
      lv_label_set_text(ui_CalibrationPopupStatusLabelMedication1Screen, "Please place 5 pills into cup. Place cup centered on weight plate.");

    }
    else if(currentCalibrationState == CalibrationState::MEASURING_PILLS){

      lv_obj_add_flag(ui_CalibrationPopupCancelButtonMedication1Screen, LV_OBJ_FLAG_HIDDEN); // cancel button hidden
      lv_obj_add_flag(ui_CalibrationPopupContinueButtonMedication1Screen, LV_OBJ_FLAG_HIDDEN); // continue button hidden
      lv_label_set_text(ui_CalibrationPopupStatusLabelMedication1Screen, "Measuring pills. Please wait.");

    }
    else if(currentCalibrationState == CalibrationState::COMPLETE){
      lv_obj_add_flag(ui_CalibrationPopupCancelButtonMedication1Screen, LV_OBJ_FLAG_HIDDEN); // cancel button hidden
      lv_obj_remove_flag(ui_CalibrationPopupContinueButtonMedication1Screen, LV_OBJ_FLAG_HIDDEN); // continue button shown
      lv_label_set_text(ui_CalibrationPopupStatusLabelMedication1Screen, "Calibration complete. Please remove pills and press continue.");

    }
    else if(currentCalibrationState == CalibrationState::IDLE){

      lv_obj_add_flag(ui_CalibrationPopupMedication1Screen, LV_OBJ_FLAG_HIDDEN);

    }



  }

  if (activeUIScreen == ui_Medication2Screen){

    MedicationData medication2Data = getMedicationData(2);

    //updates header text labels
    //update wifi label



    //update date label
    lv_label_set_text_fmt(ui_DateLabelMedication2Screen, "%s %02d/%02d/%04d", currentDayOfWeekString.c_str(), currentMonth, currentDay, currentYear);

    //update time label
    lv_label_set_text_fmt(ui_ClockLabelMedication2Screen, "%d:%02d %s", currentHour12Hour, currentMinute, currentAMorPM.c_str());

    //ALL MED 2 DETAILS HERE
    //update medication 2 screen text boxes

    if (ui_Medication2Schedule1TimeLabel != NULL && ui_Medication2Schedule2TimeLabel != NULL && ui_Medication2Schedule3TimeLabel != NULL){

      //medication 2 schedule 1 details
      int medication2Schedule1Hour = medication2Data.schedules[0].hour;
      int medication2Schedule1HourIn12HourTime = medication2Schedule1Hour;
      int medication2Schedule1Minute = medication2Data.schedules[0].minute;

      String med2Schedule1AMorPM;

      if (medication2Schedule1HourIn12HourTime >= 0 && medication2Schedule1HourIn12HourTime <= 11){
        med2Schedule1AMorPM = "AM";
      }
      else {
        med2Schedule1AMorPM = "PM";

      }

      if (medication2Schedule1HourIn12HourTime == 0){

        medication2Schedule1HourIn12HourTime = 12; //12am
      }
      else if (medication2Schedule1HourIn12HourTime >= 13 && medication2Schedule1HourIn12HourTime <= 23){

        medication2Schedule1HourIn12HourTime = medication2Schedule1HourIn12HourTime - 12;
      }


      lv_label_set_text_fmt(ui_Medication2Schedule1TimeLabel, "%d:%02d %s", medication2Schedule1HourIn12HourTime, medication2Schedule1Minute, med2Schedule1AMorPM.c_str());   //lv_label_set_text_fmt for formatted string, %d:%02d %s, means displays hour as integer, displays minute using 2 digits, and AM/PM string, KEEP CONSISTENT FOR ALL LABELS
      //.c_str()  converts into c string (note: remember UI files are in C not C++)

      //medication2 schedule 2 details

      int medication2Schedule2Hour = medication2Data.schedules[1].hour;
      int medication2Schedule2HourIn12HourTime = medication2Schedule2Hour;
      int medication2Schedule2Minute = medication2Data.schedules[1].minute;

      String med2Schedule2AMorPM;

      if (medication2Schedule2HourIn12HourTime >= 0 && medication2Schedule2HourIn12HourTime <= 11){
        med2Schedule2AMorPM = "AM";
      }
      else {
        med2Schedule2AMorPM = "PM";

      }

      if (medication2Schedule2HourIn12HourTime == 0){

        medication2Schedule2HourIn12HourTime = 12; //12am
      }
      else if (medication2Schedule2HourIn12HourTime >= 13 && medication2Schedule2HourIn12HourTime <= 23){

        medication2Schedule2HourIn12HourTime = medication2Schedule2HourIn12HourTime - 12;
      }

      lv_label_set_text_fmt(ui_Medication2Schedule2TimeLabel, "%d:%02d %s", medication2Schedule2HourIn12HourTime, medication2Schedule2Minute, med2Schedule2AMorPM.c_str());   //lv_label_set_text_fmt for formatted string, %d:%02d %s, means displays hour as integer, displays minute using 2 digits, and AM/PM string, KEEP CONSISTENT FOR ALL LABELS
      //.c_str()  converts into c string (note: remember UI files are in C not C++)

      //medication2 schedule 3 details

      int medication2Schedule3Hour = medication2Data.schedules[2].hour;
      int medication2Schedule3HourIn12HourTime = medication2Schedule3Hour;
      int medication2Schedule3Minute = medication2Data.schedules[2].minute;

      String med2Schedule3AMorPM;

      if (medication2Schedule3HourIn12HourTime >= 0 && medication2Schedule3HourIn12HourTime <= 11){
        med2Schedule3AMorPM = "AM";
      }
      else {
        med2Schedule3AMorPM = "PM";

      }

      if (medication2Schedule3HourIn12HourTime == 0){

        medication2Schedule3HourIn12HourTime = 12; //12am
      }
      else if (medication2Schedule3HourIn12HourTime >= 13 && medication2Schedule3HourIn12HourTime <= 23){

        medication2Schedule3HourIn12HourTime = medication2Schedule3HourIn12HourTime - 12;
      }

      lv_label_set_text_fmt(ui_Medication2Schedule3TimeLabel, "%d:%02d %s", medication2Schedule3HourIn12HourTime, medication2Schedule3Minute, med2Schedule3AMorPM.c_str());   //lv_label_set_text_fmt for formatted string, %d:%02d %s, means displays hour as integer, displays minute using 2 digits, and AM/PM string, KEEP CONSISTENT FOR ALL LABELS
      //.c_str()  converts into c string (note: remember UI files are in C not C++)

      //set med 2 schedule QTY labels
      int med2Sched1QTY = medication2Data.schedules[0].quantity;
      int med2Sched2QTY = medication2Data.schedules[1].quantity;
      int med2Sched3QTY = medication2Data.schedules[2].quantity;

      lv_label_set_text_fmt(ui_Medication2Schedule1QTYLabel, "%d", med2Sched1QTY);
      lv_label_set_text_fmt(ui_Medication2Schedule2QTYLabel, "%d", med2Sched2QTY);
      lv_label_set_text_fmt(ui_Medication2Schedule3QTYLabel, "%d", med2Sched3QTY);


      //update med2 schedule Weekday label
      lv_label_set_text(ui_Medication2Schedule1WeekdaysLabel, getWeekDayLabelString(medication2Data.schedules[0].weekdays).c_str());
      lv_label_set_text(ui_Medication2Schedule2WeekdaysLabel, getWeekDayLabelString(medication2Data.schedules[1].weekdays).c_str());
      lv_label_set_text(ui_Medication2Schedule3WeekdaysLabel, getWeekDayLabelString(medication2Data.schedules[2].weekdays).c_str());





      //update medication2screen calibration status

      if (ui_CalibrationStatusMedication2Screen != NULL){ //shouldnt need this check if all screens are initialized from the start but keep just in case

        if (medication2Data.isCalibrated == true){

        lv_label_set_text(ui_CalibrationStatusMedication2Screen, "READY");

        }
        else{
        lv_label_set_text(ui_CalibrationStatusMedication2Screen, "NOT READY");

        }
      }


      //set med2 pill count
      if (ui_PillCountValueMedication2Screen != NULL){ //shouldnt need this check if all screens are initialized from the start but keep just in case

      lv_label_set_text_fmt(ui_PillCountValueMedication2Screen, "%d", medication2Data.pillCount);    //note "%d" displays integer value as a string

        
      }
    }


    //medication 2 calibration popup and instrucstions
    CalibrationState currentCalibrationState = getCalibrationState();

    if (currentCalibrationState == CalibrationState::READY){

      lv_obj_remove_flag(ui_CalibrationPopupCancelButtonMedication2Screen, LV_OBJ_FLAG_HIDDEN); // cancel button shown
      lv_obj_remove_flag(ui_CalibrationPopupContinueButtonMedication2Screen, LV_OBJ_FLAG_HIDDEN); // continue button shown
      lv_label_set_text(ui_CalibrationPopupStatusLabelMedication2Screen, "Ensure collection cup is empty and centered on weight plate. Press continue.");

    }
    else if(currentCalibrationState == CalibrationState::MEASURING_BASELINE){

      lv_obj_remove_flag(ui_CalibrationPopupCancelButtonMedication2Screen, LV_OBJ_FLAG_HIDDEN); // cancel button shown
      lv_obj_add_flag(ui_CalibrationPopupContinueButtonMedication2Screen, LV_OBJ_FLAG_HIDDEN); // continue button hidden
      lv_label_set_text(ui_CalibrationPopupStatusLabelMedication2Screen, "Measuring baseline. Please wait.");

    }
    else if(currentCalibrationState == CalibrationState::WAITING_FOR_PILLS){

      lv_obj_remove_flag(ui_CalibrationPopupCancelButtonMedication2Screen, LV_OBJ_FLAG_HIDDEN); // cancel button shown
      lv_obj_remove_flag(ui_CalibrationPopupContinueButtonMedication2Screen, LV_OBJ_FLAG_HIDDEN); // continue button shown
      lv_label_set_text(ui_CalibrationPopupStatusLabelMedication2Screen, "Please place 5 pills into cup. Place cup centered on weight plate.");

    }
    else if(currentCalibrationState == CalibrationState::MEASURING_PILLS){

      lv_obj_add_flag(ui_CalibrationPopupCancelButtonMedication2Screen, LV_OBJ_FLAG_HIDDEN); // cancel button hidden
      lv_obj_add_flag(ui_CalibrationPopupContinueButtonMedication2Screen, LV_OBJ_FLAG_HIDDEN); // continue button hidden
      lv_label_set_text(ui_CalibrationPopupStatusLabelMedication2Screen, "Measuring pills. Please wait.");

    }
    else if(currentCalibrationState == CalibrationState::COMPLETE){
      lv_obj_add_flag(ui_CalibrationPopupCancelButtonMedication2Screen, LV_OBJ_FLAG_HIDDEN); // cancel button hidden
      lv_obj_remove_flag(ui_CalibrationPopupContinueButtonMedication2Screen, LV_OBJ_FLAG_HIDDEN); // continue button shown
      lv_label_set_text(ui_CalibrationPopupStatusLabelMedication2Screen, "Calibration complete. Please remove pills and press continue.");

    }
    else if(currentCalibrationState == CalibrationState::IDLE){

      lv_obj_add_flag(ui_CalibrationPopupMedication2Screen, LV_OBJ_FLAG_HIDDEN);

    }



  }

  if (activeUIScreen == ui_Medication3Screen){

    MedicationData medication3Data = getMedicationData(3);

    //updates header text labels
    //update wifi label



    //update date label
    lv_label_set_text_fmt(ui_DateLabelMedication3Screen, "%s %02d/%02d/%04d", currentDayOfWeekString.c_str(), currentMonth, currentDay, currentYear);

    //update time label
    lv_label_set_text_fmt(ui_ClockLabelMedication3Screen, "%d:%02d %s", currentHour12Hour, currentMinute, currentAMorPM.c_str());

    //ALL MED 3 DETAILS HERE
    //update medication 3 screen text boxes

    if (ui_Medication3Schedule1TimeLabel != NULL && ui_Medication3Schedule2TimeLabel != NULL && ui_Medication3Schedule3TimeLabel != NULL){

      //medication 3 schedule 1 details
      int medication3Schedule1Hour = medication3Data.schedules[0].hour;
      int medication3Schedule1HourIn12HourTime = medication3Schedule1Hour;
      int medication3Schedule1Minute = medication3Data.schedules[0].minute;

      String med3Schedule1AMorPM;

      if (medication3Schedule1HourIn12HourTime >= 0 && medication3Schedule1HourIn12HourTime <= 11){
        med3Schedule1AMorPM = "AM";
      }
      else {
        med3Schedule1AMorPM = "PM";

      }

      if (medication3Schedule1HourIn12HourTime == 0){

        medication3Schedule1HourIn12HourTime = 12; //12am
      }
      else if (medication3Schedule1HourIn12HourTime >= 13 && medication3Schedule1HourIn12HourTime <= 23){

        medication3Schedule1HourIn12HourTime = medication3Schedule1HourIn12HourTime - 12;
      }


      lv_label_set_text_fmt(ui_Medication3Schedule1TimeLabel, "%d:%02d %s", medication3Schedule1HourIn12HourTime, medication3Schedule1Minute, med3Schedule1AMorPM.c_str());   //lv_label_set_text_fmt for formatted string, %d:%02d %s, means displays hour as integer, displays minute using 2 digits, and AM/PM string, KEEP CONSISTENT FOR ALL LABELS
      //.c_str()  converts into c string (note: remember UI files are in C not C++)

      //medication3 schedule 2 details

      int medication3Schedule2Hour = medication3Data.schedules[1].hour;
      int medication3Schedule2HourIn12HourTime = medication3Schedule2Hour;
      int medication3Schedule2Minute = medication3Data.schedules[1].minute;

      String med3Schedule2AMorPM;

      if (medication3Schedule2HourIn12HourTime >= 0 && medication3Schedule2HourIn12HourTime <= 11){
        med3Schedule2AMorPM = "AM";
      }
      else {
        med3Schedule2AMorPM = "PM";

      }

      if (medication3Schedule2HourIn12HourTime == 0){

        medication3Schedule2HourIn12HourTime = 12; //12am
      }
      else if (medication3Schedule2HourIn12HourTime >= 13 && medication3Schedule2HourIn12HourTime <= 23){

        medication3Schedule2HourIn12HourTime = medication3Schedule2HourIn12HourTime - 12;
      }

      lv_label_set_text_fmt(ui_Medication3Schedule2TimeLabel, "%d:%02d %s", medication3Schedule2HourIn12HourTime, medication3Schedule2Minute, med3Schedule2AMorPM.c_str());   //lv_label_set_text_fmt for formatted string, %d:%02d %s, means displays hour as integer, displays minute using 2 digits, and AM/PM string, KEEP CONSISTENT FOR ALL LABELS
      //.c_str()  converts into c string (note: remember UI files are in C not C++)

      //medication3 schedule 3 details

      int medication3Schedule3Hour = medication3Data.schedules[2].hour;
      int medication3Schedule3HourIn12HourTime = medication3Schedule3Hour;
      int medication3Schedule3Minute = medication3Data.schedules[2].minute;

      String med3Schedule3AMorPM;

      if (medication3Schedule3HourIn12HourTime >= 0 && medication3Schedule3HourIn12HourTime <= 11){
        med3Schedule3AMorPM = "AM";
      }
      else {
        med3Schedule3AMorPM = "PM";

      }

      if (medication3Schedule3HourIn12HourTime == 0){

        medication3Schedule3HourIn12HourTime = 12; //12am
      }
      else if (medication3Schedule3HourIn12HourTime >= 13 && medication3Schedule3HourIn12HourTime <= 23){

        medication3Schedule3HourIn12HourTime = medication3Schedule3HourIn12HourTime - 12;
      }

      lv_label_set_text_fmt(ui_Medication3Schedule3TimeLabel, "%d:%02d %s", medication3Schedule3HourIn12HourTime, medication3Schedule3Minute, med3Schedule3AMorPM.c_str());   //lv_label_set_text_fmt for formatted string, %d:%02d %s, means displays hour as integer, displays minute using 2 digits, and AM/PM string, KEEP CONSISTENT FOR ALL LABELS
      //.c_str()  converts into c string (note: remember UI files are in C not C++)

      //set med 3 schedule QTY labels
      int med3Sched1QTY = medication3Data.schedules[0].quantity;
      int med3Sched2QTY = medication3Data.schedules[1].quantity;
      int med3Sched3QTY = medication3Data.schedules[2].quantity;

      lv_label_set_text_fmt(ui_Medication3Schedule1QTYLabel, "%d", med3Sched1QTY);
      lv_label_set_text_fmt(ui_Medication3Schedule2QTYLabel, "%d", med3Sched2QTY);
      lv_label_set_text_fmt(ui_Medication3Schedule3QTYLabel, "%d", med3Sched3QTY);


      //update med3 schedule Weekday label
      lv_label_set_text(ui_Medication3Schedule1WeekdaysLabel, getWeekDayLabelString(medication3Data.schedules[0].weekdays).c_str());
      lv_label_set_text(ui_Medication3Schedule2WeekdaysLabel, getWeekDayLabelString(medication3Data.schedules[1].weekdays).c_str());
      lv_label_set_text(ui_Medication3Schedule3WeekdaysLabel, getWeekDayLabelString(medication3Data.schedules[2].weekdays).c_str());





      //update medication3screen calibration status
      if (ui_CalibrationStatusMedication3Screen != NULL){ //shouldnt need this check if all screens are initialized from the start but keep just in case

        if (medication3Data.isCalibrated == true){

        lv_label_set_text(ui_CalibrationStatusMedication3Screen, "READY");

        }
        else{
        lv_label_set_text(ui_CalibrationStatusMedication3Screen, "NOT READY");

        }
      }


      //set med3 pill count
      if (ui_PillCountValueMedication3Screen != NULL){ //shouldnt need this check if all screens are initialized from the start but keep just in case

      lv_label_set_text_fmt(ui_PillCountValueMedication3Screen, "%d", medication3Data.pillCount);    //note "%d" displays integer value as a string

        
      }
    }


    //medication 3 calibration popup and instrucstions
    CalibrationState currentCalibrationState = getCalibrationState();

    if (currentCalibrationState == CalibrationState::READY){

      lv_obj_remove_flag(ui_CalibrationPopupCancelButtonMedication3Screen, LV_OBJ_FLAG_HIDDEN); // cancel button shown
      lv_obj_remove_flag(ui_CalibrationPopupContinueButtonMedication3Screen, LV_OBJ_FLAG_HIDDEN); // continue button shown
      lv_label_set_text(ui_CalibrationPopupStatusLabelMedication3Screen, "Ensure collection cup is empty and centered on weight plate. Press continue.");

    }
    else if(currentCalibrationState == CalibrationState::MEASURING_BASELINE){

      lv_obj_remove_flag(ui_CalibrationPopupCancelButtonMedication3Screen, LV_OBJ_FLAG_HIDDEN); // cancel button shown
      lv_obj_add_flag(ui_CalibrationPopupContinueButtonMedication3Screen, LV_OBJ_FLAG_HIDDEN); // continue button hidden
      lv_label_set_text(ui_CalibrationPopupStatusLabelMedication3Screen, "Measuring baseline. Please wait.");

    }
    else if(currentCalibrationState == CalibrationState::WAITING_FOR_PILLS){

      lv_obj_remove_flag(ui_CalibrationPopupCancelButtonMedication3Screen, LV_OBJ_FLAG_HIDDEN); // cancel button shown
      lv_obj_remove_flag(ui_CalibrationPopupContinueButtonMedication3Screen, LV_OBJ_FLAG_HIDDEN); // continue button shown
      lv_label_set_text(ui_CalibrationPopupStatusLabelMedication3Screen, "Please place 5 pills into cup. Place cup centered on weight plate.");

    }
    else if(currentCalibrationState == CalibrationState::MEASURING_PILLS){

      lv_obj_add_flag(ui_CalibrationPopupCancelButtonMedication3Screen, LV_OBJ_FLAG_HIDDEN); // cancel button hidden
      lv_obj_add_flag(ui_CalibrationPopupContinueButtonMedication3Screen, LV_OBJ_FLAG_HIDDEN); // continue button hidden
      lv_label_set_text(ui_CalibrationPopupStatusLabelMedication3Screen, "Measuring pills. Please wait.");

    }
    else if(currentCalibrationState == CalibrationState::COMPLETE){
      lv_obj_add_flag(ui_CalibrationPopupCancelButtonMedication3Screen, LV_OBJ_FLAG_HIDDEN); // cancel button hidden
      lv_obj_remove_flag(ui_CalibrationPopupContinueButtonMedication3Screen, LV_OBJ_FLAG_HIDDEN); // continue button shown
      lv_label_set_text(ui_CalibrationPopupStatusLabelMedication3Screen, "Calibration complete. Please remove pills and press continue.");

    }
    else if(currentCalibrationState == CalibrationState::IDLE){

      lv_obj_add_flag(ui_CalibrationPopupMedication3Screen, LV_OBJ_FLAG_HIDDEN);

    }
  }

  if (activeUIScreen == ui_ModifyMedicationScheduleScreen){

    //updates header text labels
    //update wifi label



    //update date label
    lv_label_set_text_fmt(ui_DateLabelChangeMedicationScreen, "%s %02d/%02d/%04d", currentDayOfWeekString.c_str(), currentMonth, currentDay, currentYear);

    //update time label
    lv_label_set_text_fmt(ui_ClockLabelChangeMedicationScreen, "%d:%02d %s", currentHour12Hour, currentMinute, currentAMorPM.c_str());



  }

  if (activeUIScreen == ui_SettingsScreen){

    //updates header text labels
    //update wifi label

    //update date label
    lv_label_set_text_fmt(ui_DateLabelSettingsScreen, "%s %02d/%02d/%04d", currentDayOfWeekString.c_str(), currentMonth, currentDay, currentYear);

    //update time label
    lv_label_set_text_fmt(ui_ClockLabelSettingsScreen, "%d:%02d %s", currentHour12Hour, currentMinute, currentAMorPM.c_str());



  }

  if (activeUIScreen == ui_WifiSettingsScreen){

    //updates header text labels
    //update wifi label



    //update date label
    lv_label_set_text_fmt(ui_DateLabelWifiSettingsScreen, "%s %02d/%02d/%04d", currentDayOfWeekString.c_str(), currentMonth, currentDay, currentYear);

    //update time label
    lv_label_set_text_fmt(ui_ClockLabelWifiSettingsScreen, "%d:%02d %s", currentHour12Hour, currentMinute, currentAMorPM.c_str());



  }

  if (activeUIScreen == ui_DateAndTimeSettingsScreen){

    //updates header text labels
    //update wifi label



    //update date label
    lv_label_set_text_fmt(ui_DateLabelDateAndTimeScreen, "%s %02d/%02d/%04d", currentDayOfWeekString.c_str(), currentMonth, currentDay, currentYear);

    //update time label
    lv_label_set_text_fmt(ui_ClockLabelDateAndTimeSettingsScreen, "%d:%02d %s", currentHour12Hour, currentMinute, currentAMorPM.c_str());
    



  }

  if (activeUIScreen == ui_SecuritySettingsScreen){


    LockState activeState = getCurrentLockState();

    //updates header text labels
    //update wifi label



    //update date label
    lv_label_set_text_fmt(ui_DateLabelSecurityScreen, "%s %02d/%02d/%04d", currentDayOfWeekString.c_str(), currentMonth, currentDay, currentYear);

    //update time label
    lv_label_set_text_fmt(ui_ClockLabelSecuritySettingsScreen, "%d:%02d %s", currentHour12Hour, currentMinute, currentAMorPM.c_str());


    if (activeState == LockState::UNLOCKED){

      //make popup visible
      lv_obj_remove_flag(ui_DeviceUnlockPopupSecuritySettingsScreen, LV_OBJ_FLAG_HIDDEN);

      //update title label
      lv_label_set_text(ui_DeviceUnlockTitlePopupSecuritySettingsScreen, "Device Lid Unlocked");

      //update instruction label
      lv_label_set_text(ui_DeviceUnlockPopupInstructionsLabelSecuritySettingsScreen, "The lid will automatically relock after 5 seconds.");

      //make close button hidden
      lv_obj_add_flag(ui_DeviceUnlockPopupCloseButtonSecuritySettingsScreen, LV_OBJ_FLAG_HIDDEN);


    }
    else if (activeState == LockState::LOCKED){

      //update title label
      lv_label_set_text(ui_DeviceUnlockTitlePopupSecuritySettingsScreen, "Device Lid Locked");

      //update instruction label
      lv_label_set_text(ui_DeviceUnlockPopupInstructionsLabelSecuritySettingsScreen, "The 5 second timer has expired. Device lid relocked.");

      //make close button visible
      lv_obj_remove_flag(ui_DeviceUnlockPopupCloseButtonSecuritySettingsScreen, LV_OBJ_FLAG_HIDDEN);

    }

  }

  if (activeUIScreen == ui_NotificationsSettingsScreen){

    //updates header text labels
    //update wifi label



    //update date label
    lv_label_set_text_fmt(ui_DateLabelNotificationsSettingsScreen, "%s %02d/%02d/%04d", currentDayOfWeekString.c_str(), currentMonth, currentDay, currentYear);

    //update time label
    lv_label_set_text_fmt(ui_ClockLabelNotificationsSettingsScreen, "%d:%02d %s", currentHour12Hour, currentMinute, currentAMorPM.c_str());



  }

  if (activeUIScreen == ui_SystemOverviewSettingsScreen){

    //updates header text labels
    //update wifi label



    //update date label
    lv_label_set_text_fmt(ui_DateLabelSystemOverviewScreen, "%s %02d/%02d/%04d", currentDayOfWeekString.c_str(), currentMonth, currentDay, currentYear);

    //update time label
    lv_label_set_text_fmt(ui_ClockLabelSystemOverviewSettingsScreen, "%d:%02d %s", currentHour12Hour, currentMinute, currentAMorPM.c_str());
    



  }

  if (activeUIScreen == ui_UniversalPincodeEntryScreen){

    //updates header text labels
    //update wifi label



    //update date label
    lv_label_set_text_fmt(ui_DateLabelPincodeEntryScreen, "%s %02d/%02d/%04d", currentDayOfWeekString.c_str(), currentMonth, currentDay, currentYear);

    //update time label
    lv_label_set_text_fmt(ui_ClockLabelPincodeEntryScreen, "%d:%02d %s", currentHour12Hour, currentMinute, currentAMorPM.c_str());


    SecurityRequestState currentState = getSecurityRequestState();

    if (currentState == SecurityRequestState::ENTER_EXISTING_PIN){

      lv_label_set_text(ui_UniversalPincodeInstructionLabel, "Enter your existing 6 digit PIN.");
    }
    else if (currentState == SecurityRequestState::ENTER_NEW_PIN){
      lv_label_set_text(ui_UniversalPincodeInstructionLabel, "Enter a new 6 digit PIN.");

    }
    else if (currentState == SecurityRequestState::CONFIRM_NEW_PIN){
      lv_label_set_text(ui_UniversalPincodeInstructionLabel, "Re-enter your new PIN to confirm.");
      
    }


  }  
}

