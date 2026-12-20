#pragma once
#include <stdint.h>

class ObstacleMonitor {
    bool blocked = true;
    uint8_t clearCount = 0;
    uint32_t lastMs = 0;
    bool valid = false;
public:
    enum State { Unknown, Stop, Clear };
    State state(uint32_t now) const {
        if (!valid || now - lastMs > 300) return Unknown;
        return blocked ? Stop : Clear;
    }

    State sample(uint32_t ms, int cm) {
        if (state(ms) == Unknown || cm < 2 || cm > 400) {
            blocked = true;
            clearCount = 0;
        }
        if (cm < 2 || cm > 400) {
            valid = false;
            return Unknown;
        }
        if (valid && ms == lastMs && cm > 20) return state(ms);
        valid = true;
        lastMs = ms;
        if (cm <= 20) blocked = true;
        if (cm < 25) clearCount = 0;
        else if (blocked && ++clearCount >= 3) blocked = false;
        return state(ms);
    }
};
