#include <WiFi.h>
#include "time_utils.h"
#include "web.h"
#include "wifi.h"
#include <SPI.h>
#include <SD.h>
#include "parameters.h"
#include "sd_logger.h"

bool initSDLogger(){
  // Inicializa o barramento SPI explicitamente com os pinos definidos
  SPI.begin(SPI_SCK, SPI_MISO, SPI_MOSI, SD_CS);
// Inicializa o SD
  if (!SD.begin(SD_CS)) {
    Serial.println("Erro no SD!");
    return false;
  } else {
    Serial.println("SD OK");
    return true;
  }
}

void logDiagnosticsToSD()
{
    // 1. Obter nomes dos arquivos de forma eficiente
    // getLogFileName() já retorna um objeto String, que é aceitável aqui 
    // pois o escopo é local e curto.
    String fileName = getLogFileName();
    fileName.replace(".csv", "_diag.csv");

    // 2. Gravação do Log de Dados
    bool novoArquivo = !SD.exists(fileName);
    File file = SD.open(fileName, FILE_WRITE);
    

    if (!file) {
      Serial.println(F("Erro abrindo arquivo de diagnostico."));
        return;
    }
        if (novoArquivo) {
            file.println(F("timestamp,heap,RSSI_dBm,IP_addr"));
        }
 

    file.print(getTimestamp());

    file.print(',');

    file.print(ESP.getFreeHeap());

    file.print(',');

     if (WiFi.status() == WL_CONNECTED)
    {
    file.print(WiFi.RSSI());

    file.print(',');
    
    file.println(getIPAddress());
    }
    else{
    file.print(F("OFFLINE"));

    file.print(',');
    
    file.println(F("OFFLINE"));

    }
    
    
file.close();
}

void logReadingToSD(
    const char* suffix,
    const LogField fields[],
    size_t count){

    String fileName = getLogFileName();
    fileName.replace(".csv",String("_") + suffix + ".csv");

    // 2. Gravação do Log de Dados
    bool novoArquivo = !SD.exists(fileName);
    File file = SD.open(fileName, FILE_WRITE);
    

    if (!file) {
      Serial.println(F("Erro abrindo arquivo de logging."));
        return;
    }

  if(novoArquivo){
    for (size_t i = 0; i < count; i++){
    file.print(fields[i].name);
    if (i + 1 < count)
        file.print(',');

    else
        file.println();
    }
  }
for (size_t i = 0; i < count; i++)
{
    file.print(fields[i].value);

    if (i + 1 < count)
        file.print(',');

    else
        file.println();
}
      
    file.close();
    }

void logPhotometerReading(
    const PhotometerReading& reading)
{
    LogField fields[] =
    {
        {"timestamp", formatTimestamp(reading.timestamp)},
        {"lux", String(reading.lux,4)},
        {"mpsas", String(reading.mpsas,2)},
        {"full", String(reading.full)},
        {"ir", String(reading.ir)},
        {"gain", gainToString(reading.gain)},
        {"integration", integrationToString(reading.integration)}
    };

    logReadingToSD(
        "photometer",
        fields,
        sizeof(fields)/sizeof(fields[0]));
}