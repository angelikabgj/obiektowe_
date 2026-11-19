#pragma once
#include "Sensor.h"

class NO3Sensor : public Sensor {
public:
    NO3Sensor(double min = 0.0, double max = 300.0) : Sensor("NO3", min, max) {}

    void read_data(const std::string& file) override {
        std::ifstream f(file);
        std::string l;
        while (std::getline(f, l)) {
            std::istringstream s(l);
            double v;
            if (s >> v) {
                if (isValid(v)) latest = v;
                else Logger::instance().warn("NO3 out of range: " + std::to_string(v));
            }
        }
    }
};