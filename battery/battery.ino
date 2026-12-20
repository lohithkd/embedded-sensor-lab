#ifdef ARDUINO
#include <Arduino.h>
#else
#include <cstdio>
#endif
#include "battery.h"

#ifdef ARDUINO
#define emitLine Serial.printf
#else
#define emitLine std::printf
#endif

void replay() {
    EnergyMeter meter;
    const struct { uint32_t ms; double volts, amps; } data[] = {
        {0,12,1}, {1000,12,1}, {2000,12,2}, {8000,12,1}, {9000,12,-2}
    };
    const char* labels[] = {"start","integrated","gap","invalid","duplicate"};
    for (const auto& row : data) {
        const auto result = meter.sample(row.ms, row.volts, row.amps);
        emitLine("%lu ms  %s  %.6f Wh\n", (unsigned long)row.ms,
                 labels[result], meter.wattHours());
    }
}

#ifdef ARDUINO
void setup() {
    Serial.begin(115200);
    delay(1500);
    replay();
}
void loop() { delay(1000); }
#else
int main() { replay(); }
#endif
