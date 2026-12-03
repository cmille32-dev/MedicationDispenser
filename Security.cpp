#include "Security.h"

static SecurityRequestState currentSecurityRequestState = SecurityRequestState::IDLE;
static SecurityRequestType currentSecurityRequestType = SecurityRequestType::NONE;
bool pinEnabled = false;
static String storedPIN = "";
static String tempPIN = "";  //used as placeholder, when setting up a new pin, user should enter in pincode again to confirm it.
static bool dispenseAuthorized = false;



void dispensingRequestAuthentication(){

  tempPIN = "";
  dispenseAuthorized = false;
  currentSecurityRequestType = SecurityRequestType::DISPENSE_REQUEST;
  currentSecurityRequestState = SecurityRequestState::ENTER_EXISTING_PIN;

}

void deviceLidUnlockRequestAuthentication(){

  tempPIN = "";
  currentSecurityRequestType = SecurityRequestType::UNLOCK_LID;
  currentSecurityRequestState = SecurityRequestState::ENTER_EXISTING_PIN;

}

void pincodeChangeOrSetupRequestAuthentication(){
  
  tempPIN = "";
  if (pinEnabled == true){
    currentSecurityRequestType = SecurityRequestType::CHANGE_PIN;
    currentSecurityRequestState = SecurityRequestState::ENTER_EXISTING_PIN;

  }
  else{
    currentSecurityRequestType = SecurityRequestType::INITIAL_SETUP;
    currentSecurityRequestState = SecurityRequestState::ENTER_NEW_PIN;

  }
}

bool submitPincode(const String userEnteredPincode){

  if (userEnteredPincode.length() != 6){
    return false;
  }

  if (currentSecurityRequestState == SecurityRequestState::ENTER_NEW_PIN){

    tempPIN = userEnteredPincode; //save 1st entry so can be reentered and confirmed
    currentSecurityRequestState = SecurityRequestState::CONFIRM_NEW_PIN;

    return false;


  }
  else if (currentSecurityRequestState == SecurityRequestState::CONFIRM_NEW_PIN){

    if (userEnteredPincode == tempPIN){

      storedPIN = tempPIN;
      pinEnabled = true;
      tempPIN = "";

      currentSecurityRequestState = SecurityRequestState::SUCCESS;

      return true;
    }
    else{

      tempPIN = "";
      currentSecurityRequestState = SecurityRequestState::ENTER_NEW_PIN;

      return false;

    }
  }
  else if(currentSecurityRequestState == SecurityRequestState::ENTER_EXISTING_PIN){

    if (pinEnabled == true && (userEnteredPincode == storedPIN)){
      
      if (currentSecurityRequestType == SecurityRequestType::CHANGE_PIN){

        currentSecurityRequestState = SecurityRequestState::ENTER_NEW_PIN;
        return false;
      
      }
      else if (currentSecurityRequestType == SecurityRequestType::DISPENSE_REQUEST || currentSecurityRequestType == SecurityRequestType::UNLOCK_LID){

        if (currentSecurityRequestType == SecurityRequestType::DISPENSE_REQUEST){
          dispenseAuthorized = true;
        }

        

        currentSecurityRequestState = SecurityRequestState::SUCCESS;
        return true;
      

      }
    }

    else {
      return false;
    }
  }

  return false;

}

SecurityRequestType getSecurityRequestType(){
  return currentSecurityRequestType;
}

SecurityRequestState getSecurityRequestState(){
  return currentSecurityRequestState;

}

void resetSecurityState(){

  currentSecurityRequestState = SecurityRequestState::IDLE;
  currentSecurityRequestType = SecurityRequestType::NONE;
  tempPIN = "";

}

bool checkAndResetDispenseAuthorization(){

  if (dispenseAuthorized == true){

    dispenseAuthorized = false;
    return true;
  }

  return false;
}

