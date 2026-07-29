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

void logReadingJson(const PhotometerReading& r)
{
    Serial.print(F("{"));

    // Timestamp
    Serial.print(F("\"timestamp\":\""));
    Serial.print(formatTimestamp(r.timestamp));
    Serial.print(F("\","));

    // Lux
    Serial.print(F("\"lux\":"));
    if (isnan(r.lux)) Serial.print(F("null"));
    else Serial.print(r.lux, 4);
    Serial.print(F(","));

    // MPSAS
    Serial.print(F("\"mpsas\":"));
    if (isnan(r.mpsas)) Serial.print(F("null"));
    else Serial.print(r.mpsas, 2);
    Serial.print(F(","));

    // Leituras dos canais
    Serial.print(F("\"full\":"));
    Serial.print(r.full);
    Serial.print(F(","));

    Serial.print(F("\"ir\":"));
    Serial.print(r.ir);
    Serial.print(F(","));

    // Configurações do Sensor
    Serial.print(F("\"gain\":\""));
    Serial.print(gainToString(r.gain));
    Serial.print(F("\","));

    Serial.print(F("\"integration\":\""));
    Serial.print(integrationToString(r.integration));
    Serial.print(F("\","));

    // Estado da medição
    Serial.print(F("\"valid\":"));
    Serial.print(r.valid ? F("true") : F("false"));
    Serial.print(F(","));

    // Wi-Fi
    Serial.print(F("\"wifi\":{"));
    if (WiFi.status() == WL_CONNECTED)
    {
        Serial.print(F("\"connected\":true,"));
        Serial.print(F("\"rssi_dbm\":"));
        Serial.print(WiFi.RSSI());
        Serial.print(F(",\"ip\":\""));
        Serial.print(getIPAddress());
        Serial.print(F("\""));
    }
    else
    {
        Serial.print(F("\"connected\":false"));
    }
    Serial.print(F("},"));

    // Sistema
    Serial.print(F("\"free_heap\":"));
    Serial.print(ESP.getFreeHeap());

    Serial.println(F("}"));
}