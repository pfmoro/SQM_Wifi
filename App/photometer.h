#ifndef PHOTOMETER_H
#define PHOTOMETER_H

#include <Arduino.h>
#include <Adafruit_TSL2591.h>

struct PhotometerReading
{
    time_t timestamp;

    float lux;
    float mpsas;

    uint32_t full;
    uint32_t ir;

    tsl2591Gain_t gain;
    tsl2591IntegrationTime_t integration;

    bool valid;
};

enum class PhotometerMode
{
    Day,
    Twilight,
    Night
};

void initPhotometer();

PhotometerReading readPhotometer();

PhotometerMode getPhotometerMode();

bool photometerIsNightMode();

bool recoverPhotometer();
#endif