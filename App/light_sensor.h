#ifndef LIGHT_SENSOR_H
#define LIGHT_SENSOR_H

#include <Arduino.h>

enum SensorMode {
    MODE_DAY,
    MODE_NIGHT
};

void initLightSensor();
float readLuxAdaptive();
float calculateMPSAS(float lux);
float calculateMPSASFromRaw(uint32_t broadband, uint32_t ir);
float getCalibrationA();
float getCalibrationB();
void setCalibration(float newA, float newB);
void checkSerialCalibration();

#endif