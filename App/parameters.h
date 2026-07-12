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

constexpr uint8_t I2C_SDA = D2;
constexpr uint8_t I2C_SCL = D1;

// ===== SD =====
#define SD_CS D0

#endif