#pragma once
#include <stdint.h>
#include <math.h>

class EnergyMeter {
    uint32_t previousMs = 0;
    double previousWatts = 0;
    double totalWh = 0;
    bool ready = false;
public:
    enum Result { Started, Integrated, Gap, Invalid, Duplicate };
    double wattHours() const { return totalWh; }

    // Positive current means discharge. A missing reading breaks continuity.
    Result sample(uint32_t ms, double volts, double amps) {
        const double watts = volts * amps;
        if (!isfinite(volts) || !isfinite(amps) || !isfinite(watts) || volts < 0) {
            ready = false;
            return Invalid;
        }
        const uint32_t elapsed = ms - previousMs; // unsigned millis() wrap
        if (ready && elapsed == 0) return Duplicate;
        Result result = Started;
        if (ready) {
            if (elapsed > 5000) result = Gap;
            else {
                totalWh += (previousWatts + watts) * 0.5 * elapsed / 3600000.0;
                result = Integrated;
            }
        }
        previousMs = ms;
        previousWatts = watts;
        ready = true;
        return result;
    }
};
