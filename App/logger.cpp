#include "logger.h"
#include <ESP8266WiFi.h>
#include "time_utils.h"
#include "web.h"
#include "wifi.h"

void initLogger()
{
    Serial.begin(115200);

    while (!Serial)
    {
    }
}

void logInfo(const String& msg)
{
    Serial.print("[INFO] ");
    Serial.println(msg);
}

void logWarning(const String& msg)
{
    Serial.print("[WARN] ");
    Serial.println(msg);
}

void logError(const String& msg)
{
    Serial.print("[ERRO] ");
    Serial.println(msg);
}

void logReading(const PhotometerReading& r)
{
    Serial.println();

    Serial.println(F("--------------------------------"));

    Serial.print(F("Timestamp : "));
    Serial.println(formatTimestamp(r.timestamp));

    Serial.print(F("Lux       : "));
    Serial.println(r.lux, 4);

    Serial.print(F("MPSAS     : "));
    Serial.println(r.mpsas, 2);

    Serial.print(F("Full      : "));
    Serial.println(r.full);

    Serial.print(F("IR        : "));
    Serial.println(r.ir);

    Serial.print(F("Gain      : "));
    Serial.println(gainToString(r.gain));

    Serial.print(F("Integration : "));
    Serial.println(integrationToString(r.integration));

    Serial.print(F("Valid     : "));
    Serial.println(r.valid ? "YES" : "NO");
    Serial.print(F("WiFi RSSI : "));

    if (WiFi.status() == WL_CONNECTED)
    {
        Serial.print(WiFi.RSSI());
        Serial.println(F(" dBm"));
        Serial.print(getIPAddress());
        Serial.print("\n");
    }
    else
    {
        Serial.println(F("OFFLINE"));
    }


    Serial.print(F("Free Heap : "));
    Serial.print(ESP.getFreeHeap());
    Serial.println(F(" bytes"));
    Serial.println(F("--------------------------------"));
}