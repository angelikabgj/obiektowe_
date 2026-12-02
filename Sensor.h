#pragma once
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <ostream>
#include "Logger.h"

class Sensor {
protected:
    std::string name;
    double minV, maxV, latest = 0.0;
    bool isValid(double v) const { return v >= minV && v <= maxV; }
public:
    Sensor(std::string n, double min, double max) : name(n), minV(min), maxV(max) {}
    virtual ~Sensor() = default;
    virtual void read_data(const std::string& file) = 0;
    double getLatest() const { return latest; }
    const std::string& getName() const { return name; }

    friend std::ostream& operator<<(std::ostream& os, const Sensor& sensor) {
        os << sensor.name;
        return os;
    }
};