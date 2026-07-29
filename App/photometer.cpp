#include "photometer.h"
#include "light_sensor.h"
#include <time.h>
#include "time_utils.h"

// Reservados para futura lógica de exposição travada.
constexpr uint16_t TARGET_LOW = 5000;
constexpr uint16_t TARGET_HIGH = 40000;

constexpr uint16_t LOWER_LIMIT = 2000;
constexpr uint16_t UPPER_LIMIT = 55000;

constexpr uint8_t MAX_ADJUSTMENTS = 8;

static Adafruit_TSL2591 tsl(2591);

static tsl2591Gain_t currentGain =
    TSL2591_GAIN_MED;

static tsl2591IntegrationTime_t currentIntegration =
    TSL2591_INTEGRATIONTIME_300MS;

static PhotometerMode currentMode =
    PhotometerMode::Day;

bool recoverPhotometer()
{
    tsl.begin();

    tsl.setGain(currentGain);

    tsl.setTiming(currentIntegration);

    return true;
}

static bool isExposureTooLow(const PhotometerReading& r)
{
    return r.full < LOWER_LIMIT;
}

static bool increaseExposure(
   tsl2591Gain_t maxGain = TSL2591_GAIN_MAX,
    tsl2591IntegrationTime_t maxIntegration =
        TSL2591_INTEGRATIONTIME_600MS)
{
    if (currentIntegration < maxIntegration)
    {
        currentIntegration =
            (tsl2591IntegrationTime_t)
            (currentIntegration + 1);

        tsl.setTiming(currentIntegration);

        return true;
    }

    if (currentGain < maxGain)
    {
        currentGain =
            (tsl2591Gain_t)
            (currentGain + 1);

        tsl.setGain(currentGain);

        return true;
    }

    return false;
}

static bool isExposureTooHigh(const PhotometerReading& r)
{
    return r.full > UPPER_LIMIT;
}

static bool decreaseExposure()
{
    if (currentGain >
        TSL2591_GAIN_LOW)
    {
        currentGain =
            (tsl2591Gain_t)
            (currentGain - 1);

        tsl.setGain(currentGain);

        return true;
    }

    if (currentIntegration >
        TSL2591_INTEGRATIONTIME_100MS)
    {
        currentIntegration =
            (tsl2591IntegrationTime_t)
            (currentIntegration - 1);

        tsl.setTiming(currentIntegration);

        return true;
    }

    return false;
}

uint16_t getIntegrationDelay()
{
    switch(currentIntegration)
    {
        case TSL2591_INTEGRATIONTIME_100MS:
            return 120;

        case TSL2591_INTEGRATIONTIME_200MS:
            return 220;

        case TSL2591_INTEGRATIONTIME_300MS:
            return 320;

        case TSL2591_INTEGRATIONTIME_400MS:
            return 420;

        case TSL2591_INTEGRATIONTIME_500MS:
            return 520;

        default:
            return 620;
    }
}

static bool readRaw(PhotometerReading& r)
{
    uint32_t lum = tsl.getFullLuminosity();

    r.ir = lum >> 16;
    r.full = lum & 0xFFFF;

if (r.full == 0xFFFF)
{
    r.valid = false;
    return false;
}

if (r.full == 0 &&
    r.ir == 0)
{
    r.valid = false;
    return false;
}
    r.gain = currentGain;
    r.integration = currentIntegration;
    r.timestamp =  getCurrentTime();

    r.lux =
        tsl.calculateLux(
            r.full,
            r.ir);

    //r.mpsas =
    //    calculateMPSASFromRaw(
    //        r.full,
    //        r.ir);
    r.mpsas =calculateMPSAS(r.lux);
    r.valid = true;

    return true;
}

void initPhotometer()
{
    if (!tsl.begin())
    {
        Serial.println(F("TSL2591 erro!"));
        return;
    }

    tsl.setGain(currentGain);
    tsl.setTiming(currentIntegration);
}

void acquireDayReading(PhotometerReading& reading)
{
    if (isExposureTooHigh(reading))
    {
        if (currentGain > TSL2591_GAIN_LOW)
        {
            currentGain =
                (tsl2591Gain_t)(currentGain - 1);

            tsl.setGain(currentGain);
        }
        else if (currentIntegration >
                 TSL2591_INTEGRATIONTIME_100MS)
        {
            currentIntegration =
                (tsl2591IntegrationTime_t)
                (currentIntegration - 1);

            tsl.setTiming(currentIntegration);
        }
    }

    else if (isExposureTooLow(reading))
    {
        if (currentIntegration <
            TSL2591_INTEGRATIONTIME_300MS)
        {
            currentIntegration =
                (tsl2591IntegrationTime_t)
                (currentIntegration + 1);

            tsl.setTiming(currentIntegration);
        }
    }
}

void acquireTwilightReading(PhotometerReading& reading)
{
    uint8_t attempts = 0;

    while (attempts < MAX_ADJUSTMENTS)
    {
        if (isExposureTooLow(reading))
        {
            if (!increaseExposure(
                    TSL2591_GAIN_HIGH,
                    TSL2591_INTEGRATIONTIME_400MS))
                break;
        }

        else if (isExposureTooHigh(reading))
        {
            if (!decreaseExposure())
                break;
        }

        else
        {
            break;
        }

        delay(getIntegrationDelay());

        if (!readRaw(reading))
            break;

        attempts++;
    }
}

void acquireNightReading(PhotometerReading& reading)
{
    uint8_t attempts = 0;

    while (attempts < MAX_ADJUSTMENTS)
    {
        if (isExposureTooLow(reading))
        {
            if (!increaseExposure())
                break;
        }

        else if (isExposureTooHigh(reading))
        {
            if (!decreaseExposure())
                break;
        }

        else
        {
            //
            // exposição adequada
            //
            break;
        }

        delay(getIntegrationDelay());

        if (!readRaw(reading))
            break;

        attempts++;
    }
}

static void updatePhotometerMode(const PhotometerReading& reading)
{
    (void)reading;

    constexpr uint8_t DAY_START        = 7;
    constexpr uint8_t TWILIGHT_START   = 18;
    constexpr uint8_t NIGHT_START      = 20;
    constexpr uint8_t NIGHT_END        = 5;

    time_t now = time(nullptr);

    if (now < 100000)
    {
        currentMode = PhotometerMode::Day;
        return;
    }

    struct tm* timeinfo = localtime(&now);

    uint8_t hour = timeinfo->tm_hour;

    if (hour >= NIGHT_START || hour < NIGHT_END)
    {
        currentMode = PhotometerMode::Night;
    }
    else if ((hour >= TWILIGHT_START && hour < NIGHT_START) ||
             (hour >= NIGHT_END && hour < DAY_START))
    {
        currentMode = PhotometerMode::Twilight;
    }
    else
    {
        currentMode = PhotometerMode::Day;
    }
}

bool photometerIsNightMode()
{
    return currentMode == PhotometerMode::Night;
}

PhotometerReading readPhotometer()
{
    PhotometerReading reading;

    if (!readRaw(reading))
    {
        reading.valid = false;
        return reading;
    }

    updatePhotometerMode(reading);

    switch (currentMode)
    {
        case PhotometerMode::Day:
            acquireDayReading(reading);
            break;

        case PhotometerMode::Twilight:
            acquireTwilightReading(reading);
            break;
        
        case PhotometerMode::Night:
            acquireNightReading(reading);
            break;
    }

    return reading;
}