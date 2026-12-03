#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_MCP23X17.h>
#include "MotorControl.h"


extern Adafruit_MCP23X17 mcp;

const int STEP_PIN = 38; //GPIO38 for STEP signal

const int MOTOR1_DIR = 13; //B5 on GPIO expander
const int MOTOR1_EN = 12; //B4 on GPIO expander

const int MOTOR2_DIR = 11; //B3 on GPIO expander
const int MOTOR2_EN = 10; //B2 on GPIO expander

const int MOTOR3_DIR = 9; //B1
const int MOTOR3_EN = 8; //B0

extern const int numStepsPerRotation = 3200;
extern const int maxDispenseSteps = 100000;

//non blocking motor control variables

static bool motorRunning = false; //indicates if a motor is running
static int stepsRemaining = 0; //tracks how many steps are remaining

static unsigned long lastStepTime = 0; //records when previous step occurred
static const unsigned long stepInterval = 2000; //microseconds - sets the time between steps, may have to increase depending on how long it states to update other parts of code, note: may have to use hardware timer instead of software based timer Note: micros() returns unsigned 32 bit number

void initializeMotors()
{
  Serial.println("Entering initializeMotors");


    if (!mcp.begin_I2C(0x20, &Wire)) {
        Serial.println("ERROR: MCP23017 not found!");
        return;
    }

    Serial.println("MCP23017 initialized!");

    pinMode(STEP_PIN, OUTPUT);
    digitalWrite(STEP_PIN, LOW);

    mcp.pinMode(MOTOR1_DIR, OUTPUT);
    mcp.pinMode(MOTOR2_DIR, OUTPUT);
    mcp.pinMode(MOTOR3_DIR, OUTPUT);

    mcp.pinMode(MOTOR1_EN, OUTPUT);
    mcp.pinMode(MOTOR2_EN, OUTPUT);
    mcp.pinMode(MOTOR3_EN, OUTPUT);

    // A4988 EN is active LOW
    mcp.digitalWrite(MOTOR1_EN, HIGH);
    mcp.digitalWrite(MOTOR2_EN, HIGH);
    mcp.digitalWrite(MOTOR3_EN, HIGH);

    setMotorDirection(1, HIGH);
    setMotorDirection(2, HIGH);
    setMotorDirection(3, HIGH);

    
}


void disableAllMotors()
{
  mcp.digitalWrite(MOTOR1_EN, HIGH); //Disables motors, A4988 is ACTIVE LOW enable
  mcp.digitalWrite(MOTOR2_EN, HIGH);
  mcp.digitalWrite(MOTOR3_EN, HIGH);
}

void enableMotor(int motor)
{
  disableAllMotors();

  if (motor == 1)
    mcp.digitalWrite(MOTOR1_EN, LOW);

  if (motor == 2)
    mcp.digitalWrite(MOTOR2_EN, LOW);

  if (motor == 3)
    mcp.digitalWrite(MOTOR3_EN, LOW);

}

void setMotorDirection(int motor, bool direction)
{
  if (motor == 1)
    mcp.digitalWrite(MOTOR1_DIR, direction);

  if (motor == 2)
    mcp.digitalWrite(MOTOR2_DIR, direction);

  if (motor == 3)
    mcp.digitalWrite(MOTOR3_DIR, direction);
}


void stepMotor(int motor, int steps, bool direction)    //DONT USE, THIS IS A BLOCKING FUNCTION, FINAL IMPLEMENTATION NEEDS TO USE NON-BLOCKING FUNCTIONS
{
  setMotorDirection(motor, direction);
  enableMotor(motor);
  delayMicroseconds(10);
  for (int i = 0; i < steps; i++){
    digitalWrite(STEP_PIN, HIGH);
    delayMicroseconds(1000);
    digitalWrite(STEP_PIN, LOW);
    delayMicroseconds(1000);
  }
  digitalWrite(STEP_PIN, LOW);
  disableAllMotors();
}

bool startMotor(int motor, int steps, bool direction){

  //reject if invalid request
  if (motorRunning == true || motor < 1 || motor > 3 || steps <= 0){     //reject request if another motor is already running, or if invalid motor number is provided, or if number of steps is less than 0
    return false;

  }

  //configure the selected motor
  setMotorDirection(motor, direction);
  enableMotor(motor);
  delayMicroseconds(10);

  //initialize motor tracking variables
  stepsRemaining = steps;
  lastStepTime = micros();
  motorRunning = true;

  return true;

}

void updateMotor(){
  //non blocking motor stepping
  if (motorRunning == false){
    return;
  }

  unsigned long currentTime = micros();

  //Check whether enough time has passed for another step
  if (currentTime - lastStepTime >= stepInterval){

    //generate a single step pulse
    digitalWrite(STEP_PIN, HIGH);
    delayMicroseconds(10);
    digitalWrite(STEP_PIN, LOW);

    lastStepTime = currentTime;
    stepsRemaining--;

    //stops motor when all steps are done
    if (stepsRemaining <= 0 ){
      disableAllMotors();
      motorRunning = false;
    }
  }
}

bool isMotorRunning(){

  return motorRunning;
}

void stopMotor(){

  digitalWrite(STEP_PIN, LOW);
  disableAllMotors();

  motorRunning = false;
  stepsRemaining = 0;

}

