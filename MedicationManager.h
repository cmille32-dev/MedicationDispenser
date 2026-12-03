#ifndef MEDICATION_MANANGER_H
#define MEDICATION_MANANGER_H


#include <Arduino.h>



struct MedicationSchedule{    //USE 24 HOUR TIME FOR SIMPLICITY
  int hour;
  int minute;
  int quantity;
  bool enabled = false; //disabled by default
  bool weekdays[7];   //sunday thru saturday
};

struct MedicationData {
  String medicationName;  //name of medication
  int pillCount;          //number of pill inside medication hopper
  float averagePillADCIncrease;   //average ADC count increase per pill (averaged from 5 pills during calibration process)
  bool isCalibrated;      //whether or not a pill weight calibration as been done or not
  MedicationSchedule schedules[3]; //stores 3 scheduled times per medication
};

MedicationData getMedicationData(int medicationNumber);
void storeMedicationData(int medicationNumber, const MedicationData data);
void removeMedicationData(int medicationNumber, const MedicationData data);



#endif