#include "wifi.h"

#include <ESP8266WiFi.h>

#include "config.h"

void initWiFi()
{
    WiFi.mode(WIFI_STA);

    // Configuração de IP estático (se definido/habilitado)
    #if defined(USE_STATIC_IP) && USE_STATIC_IP
        IPAddress local_ip(LOCAL_IP);
        IPAddress gateway(GATEWAY_IP);
        IPAddress subnet(SUBNET_MASK);
        IPAddress dns(DNS_IP);
        
        // Aplica o IP estático antes de iniciar a conexão
        if (!WiFi.config(local_ip, gateway, subnet, dns)) {
            Serial.println(F("Falha ao configurar o IP estático!"));
        }
    #endif

    WiFi.begin(
        WIFI_SSID,
        WIFI_PASS);

    Serial.print(F("Conectando ao WiFi"));

   unsigned long start = millis();

while (WiFi.status() != WL_CONNECTED)
{
    delay(500);
    Serial.print('.');

    if (millis() - start > 30000)
    {
        Serial.println();
        Serial.println(F("Falha ao conectar ao WiFi."));
        return;
    }
}

    Serial.println();
    Serial.println(F("WiFi conectado."));
    Serial.print(F("SSID: "));
    Serial.println(WIFI_SSID);

    Serial.print(F("IP: "));
    Serial.println(WiFi.localIP());

    Serial.print(F("RSSI: "));
    Serial.print(WiFi.RSSI());
    Serial.println(F(" dBm"));
}

bool wifiConnected()
{
    return WiFi.status() == WL_CONNECTED;
}

String getIPAddress()
{
    if (!wifiConnected())
        return "";

    return WiFi.localIP().toString();
}