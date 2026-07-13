#include "web.h"
#include "time_utils.h"
#include "photometer.h"

#include <ESP8266WebServer.h>

ESP8266WebServer server(80);

static PhotometerReading currentReading;

void setWebReading(const PhotometerReading& reading)
{
    currentReading = reading;
}

static const char* modeToString(PhotometerMode mode)
{
    switch (mode)
    {
        case PhotometerMode::Day:
            return "Day";

        case PhotometerMode::Night:
            return "Night";

        default:
            return "Unknown";
    }
}

const char* gainToString(tsl2591Gain_t gain)
{
    switch (gain)
    {
        case TSL2591_GAIN_LOW:
            return "LOW";

        case TSL2591_GAIN_MED:
            return "MED";

        case TSL2591_GAIN_HIGH:
            return "HIGH";

        case TSL2591_GAIN_MAX:
            return "MAX";

        default:
            return "UNKNOWN";
    }
}

const char* integrationToString(
    tsl2591IntegrationTime_t integration)
{
    switch (integration)
    {
        case TSL2591_INTEGRATIONTIME_100MS:
            return "100 ms";

        case TSL2591_INTEGRATIONTIME_200MS:
            return "200 ms";

        case TSL2591_INTEGRATIONTIME_300MS:
            return "300 ms";

        case TSL2591_INTEGRATIONTIME_400MS:
            return "400 ms";

        case TSL2591_INTEGRATIONTIME_500MS:
            return "500 ms";

        case TSL2591_INTEGRATIONTIME_600MS:
            return "600 ms";

        default:
            return "UNKNOWN";
    }
}

const char* modeToString()
{
    return photometerIsNightMode() ? "Night" : "Day";
}

static String getJSON()
{
    char buffer[384];

    snprintf(
        buffer,
        sizeof(buffer),
        "{"
        "\"timestamp\":%s,"
        "\"valid\":%s,"
        "\"mode\":\"%s\","
        "\"lux\":%.4f,"
        "\"mpsas\":%.2f,"
        "\"full\":%lu,"
        "\"ir\":%lu,"
        "\"gain\":\"%s\","
        "\"integration\":\"%s\""
        "}",

        formatTimestamp(currentReading.timestamp).c_str(),
        currentReading.valid ? "true" : "false",
        modeToString(),
        currentReading.lux,
        currentReading.mpsas,
        currentReading.full,
        currentReading.ir,
        gainToString(currentReading.gain),
        integrationToString(currentReading.integration)
    );

    return String(buffer);
}

static void handleData()
{
    server.send(
        200,
        "application/json",
        getJSON());
}

static void handleRoot()
{
    server.send(
        200,
        "text/html",

        F(
        "<html>"
        "<head><title>SQM WiFi</title></head>"
        "<body>"
        "<h2>SQM WiFi</h2>"
        "<p>Servidor em funcionamento.</p>"
        "<a href=\"/data\">JSON</a><br><br>"
        "<form action=\"/reset\" method=\"POST\">"
        "<input type=\"submit\" value=\"Reiniciar ESP8266\">"
        "</form>"
        "</body>"
        "</html>"
    ));
}

void initWeb()
{
    server.on("/", handleRoot);

    server.on("/data", handleData);

    server.on("/reset", HTTP_POST, handleReset);
    server.begin();
}

void handleWeb()
{
    server.handleClient();
}

void handleReset()
{
    server.send(
        200,
        "text/html",
        "<html><body>Reiniciando...</body></html>");

    delay(500);

    ESP.restart();
}