#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_TSL2591.h>

// Objeto do sensor
Adafruit_TSL2591 tsl = Adafruit_TSL2591(2591); 

void displaySensorDetails(void) {
  sensor_t sensor;
  tsl.getSensor(&sensor);
  Serial.println(F("------------------------------------"));
  Serial.print  (F("Sensor:       ")); Serial.println(sensor.name);
  Serial.print  (F("Driver Ver:   ")); Serial.println(sensor.version);
  Serial.print  (F("Unique ID:    ")); Serial.println(sensor.sensor_id);
  Serial.print  (F("Max Value:    ")); Serial.print(sensor.max_value); Serial.println(F(" lux"));
  Serial.print  (F("Min Value:    ")); Serial.print(sensor.min_value); Serial.println(F(" lux"));
  Serial.print  (F("Resolution:   ")); Serial.print(sensor.resolution, 4); Serial.println(F(" lux"));  
  Serial.println(F("------------------------------------"));
  Serial.println(F(""));
  delay(500);
}

void configureSensor(void) {
  // Configurações de Ganho e Tempo (Importante para entender a precisão)
  // tsl.setGain(TSL2591_GAIN_LOW);    // 1x (Luz solar direta)
  tsl.setGain(TSL2591_GAIN_MED);      // 25x (Luz interna comum)
  // tsl.setGain(TSL2591_GAIN_HIGH);   // 428x (Luz baixa)
  
  tsl.setTiming(TSL2591_INTEGRATIONTIME_100MS);  // Tempo de integração curto
  // tsl.setTiming(TSL2591_INTEGRATIONTIME_300MS);

  Serial.println(F("------------------------------------"));
  Serial.print  (F("Ganho:         "));
  tsl2591Gain_t gain = tsl.getGain();
  switch(gain) {
    case TSL2591_GAIN_LOW:  Serial.println(F("1x (Low)")); break;
    case TSL2591_GAIN_MED:  Serial.println(F("25x (Med)")); break;
    case TSL2591_GAIN_HIGH: Serial.println(F("428x (High)")); break;
    case TSL2591_GAIN_MAX:  Serial.println(F("9876x (Max)")); break;
  }
  Serial.print  (F("Integração:    "));
  Serial.print((tsl.getTiming() + 1) * 100); Serial.println(F(" ms"));
  Serial.println(F("------------------------------------"));
}

void setup() {
  Serial.begin(115200);
  Serial.println(F("Iniciando Teste Completo TSL2591..."));

  // No NodeMCU, definimos os pinos I2C
  Wire.begin(D2, D1);
  Wire.setClock(100000); // Força 100kHz (Standard Mode)

  Serial.println("Tentando detectar ID do sensor...");
  
  // O TSL2591_REGISTER_DEVICE_ID é 0x12 (ou 0x92 com o comando bit)
  // Vamos ler diretamente via Wire para ver se ele responde
  Wire.beginTransmission(0x39);
  Wire.write(0xA0 | 0x12); // Protocolo de comando + endereço do ID
  Wire.endTransmission();
  Wire.requestFrom(0x39, 1);
  
  if (Wire.available()) {
    byte id = Wire.read();
    Serial.print("ID recebido do chip: 0x");
    Serial.println(id, HEX);
    
    if (id == 0x50) {
      Serial.println("ID Correto (0x50)! O problema é na inicialização da biblioteca.");
    } else {
      Serial.println("ID Incorreto! Isso pode ser ruído ou o sensor é um modelo levemente diferente.");
    }
  } else {
    Serial.println("O sensor não respondeu ao pedido de ID.");
  }
  if (!tsl.begin()) {
    Serial.println(F("Sensor TSL2591 não encontrado! Verifique a fiação."));
    while (1);
  }

  displaySensorDetails();
  configureSensor();
}

void loop() {
  // 1. Extração de Dados Brutos (Raw Data)
  // O TSL2591 possui dois canais: CH0 (Full Spectrum) e CH1 (Infrared)
  uint32_t lum = tsl.getFullLuminosity();
  uint16_t ir, full;
  ir = lum >> 16;
  full = lum & 0xFFFF;

  // 2. Extração via Evento (Padronizado pela Adafruit Sensor)
  sensors_event_t event;
  tsl.getEvent(&event);

  // 3. Print de todas as informações
  Serial.println(F("======= LEITURA ATUAL ======="));
  
  // Dados Brutos
  Serial.print(F("[Raw] Full Spectrum: ")); Serial.println(full);
  Serial.print(F("[Raw] Infrared:      ")); Serial.println(ir);
  Serial.print(F("[Raw] Visible:       ")); Serial.println(full - ir); // Cálculo manual do visível

  // Dados Processados
  if ((event.light == 0) | (event.light > 4294966000.0) | (event.light <-4294966000.0)) {
    // Se o sensor saturar ou não houver luz suficiente para o cálculo
    Serial.println(F("[Lux] Erro de Leitura ou Saturação"));
  } else {
    Serial.print(F("[Lux] Intensidade:   ")); Serial.print(event.light, 6); Serial.println(F(" lux"));
  }

  // Cálculo de Lux alternativo (via função direta da lib)
  float lux_calculado = tsl.calculateLux(full, ir);
  Serial.print(F("[Lux] Calculado:     ")); Serial.print(lux_calculado, 6); Serial.println(F(" lux"));

  Serial.println(F("============================\n"));

  delay(2000);
}