#ifndef WEB_H
#define WEB_H

#include "photometer.h"

void initWeb();

void handleWeb();

void setWebReading(const PhotometerReading& reading);

void handleReset();

const char* gainToString(
    tsl2591Gain_t gain);

const char* integrationToString(
    tsl2591IntegrationTime_t integration);

#endif