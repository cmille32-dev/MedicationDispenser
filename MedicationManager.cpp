#include "MedicationManager.h"


static MedicationData medications[3];

MedicationData getMedicationData(int medicationNumber){
  if (medicationNumber < 1 || medicationNumber > 3){
    return MedicationData{};
  }

  return medications[medicationNumber-1];

}

void storeMedicationData(int medicationNumber, const MedicationData data){

  if (medicationNumber < 1 || medicationNumber > 3){
    return;
  }

  medications[medicationNumber - 1] = data;
}

void removeMedicationData(int medicationNumber, const MedicationData data){
  
  if(medicationNumber < 1 || medicationNumber > 3){
    return;
  }

  medications[medicationNumber - 1] = MedicationData{};

}