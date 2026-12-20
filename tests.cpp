#include <cassert>
#include <cstdio>
#include "battery/battery.h"
#include "obstacle/obstacle.h"

int main() {
    using E = EnergyMeter;
    E meter;
    assert(meter.sample(0, 12, 1) == E::Started);
    assert(meter.sample(0, 12, 99) == E::Duplicate);
    assert(meter.sample(1000, 12, 2) == E::Integrated);
    assert(fabs(meter.wattHours() - 0.005) < 1e-10);
    assert(meter.sample(6001, 12, -2) == E::Gap);
    assert(meter.sample(11001, 12, -2) == E::Integrated);
    assert(fabs(meter.wattHours() - (0.005 - 120.0/3600)) < 1e-10);
    assert(meter.sample(11500, -1, 2) == E::Invalid);
    assert(meter.sample(12000, 12, NAN) == E::Invalid);
    assert(meter.sample(13000, 12, 1) == E::Started);
    E wrap;
    wrap.sample(UINT32_MAX - 499, 9, 1);
    wrap.sample(500, 9, 1);
    assert(fabs(wrap.wattHours() - 0.0025) < 1e-10);

    using O = ObstacleMonitor;
    O sensor;
    assert(sensor.state(0) == O::Unknown);
    assert(sensor.sample(0, 25) == O::Stop);
    assert(sensor.sample(0, 25) == O::Stop);
    assert(sensor.sample(100, 25) == O::Stop);
    assert(sensor.sample(200, 25) == O::Clear);
    assert(sensor.sample(300, 21) == O::Clear);
    assert(sensor.sample(300, 20) == O::Stop);
    sensor.sample(400, 30);
    sensor.sample(500, 30);
    assert(sensor.sample(600, 24) == O::Stop);
    assert(sensor.sample(700, 30) == O::Stop);
    assert(sensor.sample(800, 0) == O::Unknown);
    assert(sensor.sample(900, 401) == O::Unknown);
    assert(sensor.sample(1000, 400) == O::Stop);
    assert(sensor.sample(1100, 30) == O::Stop);
    assert(sensor.sample(1200, 30) == O::Clear);
    assert(sensor.state(1500) == O::Clear);
    assert(sensor.state(1501) == O::Unknown);
    assert(sensor.sample(1600, 30) == O::Stop);
    O rollover;
    rollover.sample(UINT32_MAX - 100, 35);
    rollover.sample(UINT32_MAX - 50, 35);
    assert(rollover.sample(10, 35) == O::Clear);
    std::puts("PASS: energy and obstacle checks");
}
