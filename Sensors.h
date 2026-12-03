#ifndef Sensors_h
#define Sensors_h


constexpr int IR1_SIGNAL = 7; //A7 on GPIO expander
constexpr int IR2_SIGNAL = 6; //A6 on GPIO expander
constexpr int IR3_SIGNAL = 5; //A5 on GPIO expander

void initializeIRSensors();
bool isBeamBroken(int sensorPin); 
int getIRPinForMotor(int motor);



//Load cell (NAU7802)

bool initializeLoadCell();
bool readLoadCellNonBlocking(int32_t &reading);


#endif
