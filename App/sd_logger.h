#ifndef SD_LOGGER_H
#define SD_LOGGER_H

#include <Arduino.h>
#include "photometer.h"

struct LogField
{
    const char* name;
    String value;
};

bool initSDLogger();

void logReadingToSD(
    const char* suffix,
    const LogField fields[],
    size_t count);

void logDiagnosticsToSD();


void logPhotometerReading(
    const PhotometerReading& reading);

#endif