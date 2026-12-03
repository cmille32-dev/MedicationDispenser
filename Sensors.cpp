#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_MCP23X17.h>
#include <Adafruit_NAU7802.h>
#include "Sensors.h"


extern Adafruit_MCP23X17 mcp;

//IR SENSORS
void initializeIRSensors(){

  mcp.pinMode(IR1_SIGNAL, INPUT_PULLUP);
  mcp.pinMode(IR2_SIGNAL, INPUT_PULLUP);
  mcp.pinMode(IR3_SIGNAL, INPUT_PULLUP);
}

bool isBeamBroken(int sensorPin){
  return mcp.digitalRead(sensorPin) == LOW;
}

int getIRPinForMotor(int motor){
    if (motor == 1){       
        return 7;
    } 
    if (motor == 2){      
        return 6;
    }
    if (motor == 3) {
        return 5;
    }

    Serial.println("invalid motor number");
    return -1;             
}

//LOAD CELL SENSOR

Adafruit_NAU7802 nau;

int32_t loadCellOffset = 0;

bool initializeLoadCell() {

    if (!nau.begin()) {
        Serial.println("NAU7802 initialization failed!");
        return false;
    }

    nau.setLDO(NAU7802_3V0);
    nau.setGain(NAU7802_GAIN_128);
    nau.setRate(NAU7802_RATE_10SPS);

    if (!nau.calibrate(NAU7802_CALMOD_INTERNAL)) {
        Serial.println("NAU7802 calibration failed!");
        return false;
    }

    Serial.println("Load cell initialized successfully.");

    return true;
}

bool readLoadCellNonBlocking(int32_t &reading){         // NOTEEEE: & inside--> defines a references, allows function to acess and modify the original value

    //check if ADC has new sample availabe: 
    if (nau.available() == false){
        return false;
    }

    //read the ADC and subtract the existing tare offset
    reading = nau.read() - loadCellOffset;

    return true;
}
