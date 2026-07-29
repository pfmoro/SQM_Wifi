#include "light_sensor.h"
#include <math.h>
#include <Arduino.h>
#include <ArduinoJson.h>

// parâmetros calibráveis
static float a = 12.6f;
static float b = 2.5f;


float getCalibrationA() {
    return a;
}

float getCalibrationB() {
    return b;
}
void setCalibration(float newA, float newB) {
    a = newA;
    b = newB;
}

// versão simples
float calculateMPSAS(float lux) {
    if (lux <= 0) return NAN;

    float L = (lux > 0.0001f) ? lux : 0.0001f;
    return a - b * log10(L);
}

// versão com canais brutos (melhor)
float calculateMPSASFromRaw(uint32_t broadband, uint32_t ir) {
    float corrected = (float)(broadband - ir);

    if (corrected <= 0) return NAN;

    float L = (corrected > 1.0f) ? corrected : 1.0f;
    return a - b * log10(L);
}

#include <Arduino.h>
#include <ArduinoJson.h>

// Exemplo da chamada no seu loop principal:
// void loop() {
//   checkSerialCalibration();
//   // ... restante da lógica do seu projeto SQM
// }

void checkSerialCalibration() {
  if (Serial.available() > 0) {
    // Lê até a quebra de linha enviada pelo Python
    String input = Serial.readStringUntil('\n');
    input.trim();

    if (input.length() == 0) return;

    // Aloca documento JSON para parsing
    StaticJsonDocument<200> doc;
    DeserializationError error = deserializeJson(doc, input);

    if (error) {
      // Retorna log de erro no formato JSON Serial
      Serial.println("{\"status\":\"error\",\"message\":\"JSON invalido\"}");
      return;
    }

    // Verifica se os campos de calibração 'A' e 'B' existem
    if (doc.containsKey("A") && doc.containsKey("B")) {
      float paramA = doc["A"];
      float paramB = doc["B"];

      // Aplica a calibração no objeto do seu sensor
      // (Ajuste o nome do objeto 'lightSensor' conforme declarado no seu main)
      setCalibration(paramA, paramB);

      // Resposta de confirmação via Serial
      Serial.print("{\"status\":\"success\",\"A\":");
      Serial.print(paramA, 4);
      Serial.print(",\"B\":");
      Serial.print(paramB, 4);
      Serial.println("}");
    }
  }
}