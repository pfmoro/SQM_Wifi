#ifndef PARAMETERS_H
#define PARAMETERS_H

// ========================
// Intervalos (ms)
// ========================

constexpr unsigned long SENSOR_INTERVAL = 5000;
constexpr unsigned long THINGSPEAK_INTERVAL = 600000;

// ========================
// I2C
// ========================

#define I2C_SDA 21
#define I2C_SCL 22

// ===== SD =====
#define SD_CS   5
#define SPI_MOSI 23
#define SPI_MISO 19
#define SPI_SCK  18

#endif