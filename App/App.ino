#include <Wire.h>
#include <ESP8266WiFi.h>
#include "time_utils.h"

#include "config.h"
#include "parameters.h"
#include "light_sensor.h"
#include "photometer.h"
#include "thingspeak_client.h"
#include "time_utils.h"
#include "web.h"
#include "wifi.h"
#include "logger.h"
#include "sd_logger.h"

static PhotometerReading currentReading;
static uint8_t invalidReadings = 0;

// ===== TIMERS =====
unsigned long tSensores = 0;
unsigned long tEnvio = 0;

void setup() {
  // put your setup code here, to run once:
  initLogger();

  Serial.println("Iniciando SQM Web");
  //initWiFi();
  // I2C
  Wire.begin(I2C_SDA, I2C_SCL);

  //initTime();

  initPhotometer();

  //initWeb();

  //initSDLogger();
}

void loop() {
  // put your main code here, to run repeatedly:
unsigned long now = millis();
checkSerialCalibration(); // Procura por mensagens com parametros de calibração
 if (now - tSensores > SENSOR_INTERVAL) {
  tSensores = now;
  currentReading = readPhotometer();
  //setWebReading(currentReading);
  //logReading(currentReading);
  logReadingJson(currentReading);  //Para uso via Serial
 }


  if (now - tEnvio > THINGSPEAK_INTERVAL) {
    tEnvio = now;
    if (currentReading.valid)
        {       
    invalidReadings = 0;
    //logPhotometerReading(currentReading);

    //sendToThingSpeak(currentReading);
        }
    else
{
    invalidReadings++;

    logWarning("Leitura invalida.");
}
    //logDiagnosticsToSD();
  }
if (invalidReadings >= 3)
{
    logError("Reiniciando fotometro por leituras invalidas.");
    delay(1000);
    recoverPhotometer();
    

    if (invalidReadings >= 4){
      logError("Reiniciando ESP por leituras invalidas.");
      delay(1000);
      ESP.restart();
    }
}
  
handleWeb();
}
