#ifdef ARDUINO
#include <Arduino.h>
#else
#include <cstdio>
#endif
#include "obstacle.h"

#ifdef ARDUINO
#define emitLine Serial.printf
#else
#define emitLine std::printf
#endif

void replay() {
    ObstacleMonitor monitor;
    const int distances[] = {30,30,28,22,19,26,27,0,32,33,34};
    const char* labels[] = {"UNKNOWN","STOP","CLEAR"};
    uint32_t ms = 0;
    for (int cm : distances) {
        const auto result = monitor.sample(ms, cm);
        emitLine("%lu ms  %d cm  %s\n", (unsigned long)ms, cm, labels[result]);
        ms += 100;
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
