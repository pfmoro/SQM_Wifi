#ifndef THINGSPEAK_CLIENT_H
#define THINGSPEAK_CLIENT_H

#include "photometer.h"

void sendToThingSpeak(const PhotometerReading& reading);

#endif