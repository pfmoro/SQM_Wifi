#ifndef LOGGER_H
#define LOGGER_H

#include "photometer.h"

void initLogger();

void logInfo(const String& msg);

void logWarning(const String& msg);

void logError(const String& msg);

void logReading(const PhotometerReading& reading);

void logReadingJson(const PhotometerReading& r);
#endif