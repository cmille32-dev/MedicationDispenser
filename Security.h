#ifndef SECURITY_H
#define SECURITY_H

#include <Arduino.h>

enum class SecurityRequestType{
  NONE,                     //default state
  DISPENSE_REQUEST,        //user must verify existing pin before startSessionController(); is called       
  UNLOCK_LID,             //type in existing pin. device is locked by default, passcode is REQUIRED in order to unlock device
  CHANGE_PIN,           //change existing pin, user should verify existing pin, then type in new pin, and then verify new pin again
  INITIAL_SETUP       //create pin , user should     type in new pin, then verify new pin again 
};

enum class SecurityRequestState{
  IDLE,               
  ENTER_EXISTING_PIN,     //if a pin already exists          
  ENTER_NEW_PIN,          //if no pin exists      
  CONFIRM_NEW_PIN,        
  SUCCESS,
  ERROR

};

void dispensingRequestAuthentication();
void deviceLidUnlockRequestAuthentication();
void pincodeChangeOrSetupRequestAuthentication();
bool submitPincode(const String userEnteredPincode);
SecurityRequestType getSecurityRequestType();
SecurityRequestState getSecurityRequestState();
void resetSecurityState();
bool checkAndResetDispenseAuthorization();














#endif