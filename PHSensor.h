#pragma once
#include "Sensor.h"

class PHSensor : public Sensor {
public:
    PHSensor(double min = 4.0, double max = 9.0) : Sensor("PH", min, max) {}

    void read_data(const std::string& file) override {
        std::ifstream f(file);
        std::string l;
        while (std::getline(f, l)) {
            std::istringstream s(l);
            double v;
            if (s >> v) {
                if (isValid(v)) latest = v;
                else Logger::instance().warn("PH out of range: " + std::to_string(v));
            }
        }
    }
};