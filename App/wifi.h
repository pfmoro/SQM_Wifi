#ifndef WIFI_MANAGER_H
#define WIFI_MANAGER_H

#include <Arduino.h>

void initWiFi();

bool wifiConnected();

String getIPAddress();

#endif