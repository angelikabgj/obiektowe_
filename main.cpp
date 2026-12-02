#include <iostream>
#include <memory>
#include "Properties.h"
#include "Meter.h"
#include "PHSensor.h"
#include "TempSensor.h"
#include "NO3Sensor.h"

int main() {
    Properties props;
    props.load("sensor.conf");

    Meter meter;
    meter.init(props);
    meter.display();


    auto ph = std::make_unique<PHSensor>(props.getDouble("ph_min", 4.0), props.getDouble("ph_max", 9.0));
    auto temp = std::make_unique<TempSensor>(props.getDouble("temp_min", 0.0), props.getDouble("temp_max", 40.0));
    auto no3 = std::make_unique<NO3Sensor>(props.getDouble("no3_min", 0.0), props.getDouble("no3_max", 300.0));

    meter += std::move(ph);
    meter += std::move(temp);
    meter += std::move(no3);

    std::cout << "\nLista sensorow w Meter (operator<<):\n" << meter;

    return 0;
}