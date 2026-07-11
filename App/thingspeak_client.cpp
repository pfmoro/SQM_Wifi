#include "thingspeak_client.h"
#include "photometer.h"
#include "config.h"
#include "globals.h"

#include <ESP8266WiFi.h>
#include <WiFiClient.h>

WiFiClient client;

void sendToThingSpeak(const PhotometerReading& reading)
{
    if (!client.connect(TS_SERVER, 80))
    {
        Serial.println(F("Erro conexao ThingSpeak"));
        return;
    }

    String url = "/update?api_key=" + String(TS_API_KEY);

    float values[2] =
    {
        reading.lux,
        reading.mpsas
    };

    for (int i = 0; i < THINGSPEAK_FIELDS; i++)
    {
        if (fieldMap[i] > 0)
        {
            url += "&field" +
                   String(fieldMap[i]) +
                   "=" +
                   String(values[i], 4);
        }
    }

    client.print(
        String("GET ") + url + " HTTP/1.1\r\n" +
        "Host: " + TS_SERVER + "\r\n" +
        "Connection: close\r\n\r\n"
    );

    Serial.println(F("Enviado ao ThingSpeak"));
}