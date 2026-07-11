#include "time_utils.h"
#include <time.h>

constexpr long GMT_OFFSET_SEC = -3L * 3600L;
constexpr int DAYLIGHT_OFFSET_SEC = 0;

void initTime() {
    configTime(GMT_OFFSET_SEC, DAYLIGHT_OFFSET_SEC, "pool.ntp.org", "time.nist.gov");
}

time_t getCurrentTime()
{
    return time(nullptr);
}

String getTimestamp() {
    return formatTimestamp(getCurrentTime());
}

String getLogFileName() {
    time_t now = getCurrentTime();

    if (now < 100000) {
        return "/unsynced.txt";
    }

    struct tm* timeinfo = localtime(&now);

    char buffer[20];
    strftime(buffer, sizeof(buffer), "/%Y-%m-%d.csv", timeinfo);

    return String(buffer);
}

String formatTimestamp(time_t timestamp)
{
    if (timestamp < 100000)
    {
        return "TIME_NOT_SYNCED";
    }

    struct tm* timeinfo = localtime(&timestamp);

    char buffer[25];

    strftime(
        buffer,
        sizeof(buffer),
        "%Y-%m-%d %H:%M:%S",
        timeinfo);

    return String(buffer);
}