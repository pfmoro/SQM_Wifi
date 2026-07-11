#ifndef TIME_UTILS_H
#define TIME_UTILS_H

#include <Arduino.h>
#include <time.h>

void initTime();
String getTimestamp();
String getLogFileName();

time_t getCurrentTime();
String formatTimestamp(time_t timestamp);
#endif