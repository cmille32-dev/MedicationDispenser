#ifndef MotorControl_h
#define MotorControl_h

extern const int numStepsPerRotation;
extern const int maxDispenseSteps;

void initializeMotors();
void disableAllMotors();
void enableMotor(int motor);
void setMotorDirection(int motor, bool direction);
void stepMotor(int motor, int steps, bool direction);
void updateMotor();
bool startMotor(int motor, int steps, bool direction);
bool isMotorRunning(); //motorRunning is static in motorControl, need function to tell other files if motor is running --> encapsulation
void stopMotor(); // to be used when a IR break is detected, motor only needs to rotate until X number of IR breaks occur, where X is the requested number of pills




#endif