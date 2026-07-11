#include "light_sensor.h"
#include <math.h>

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