#pragma once
#include "Sensor.h"
#include <vector>
#include <utility>

class TempSensor : public Sensor {
    std::vector<std::pair<std::string, double>> records;
public:
    TempSensor(double min = 0.0, double max = 40.0) : Sensor("Temp", min, max) {}

    void read_data(const std::string& file) override {
        std::ifstream f(file);
        std::string l;
        while (std::getline(f, l)) {
            if (l.empty()) continue;
            size_t c = l.find(',');
            std::string room = (c != std::string::npos) ? l.substr(0, c) : "Unknown";
            std::string valStr = (c != std::string::npos) ? l.substr(c + 1) : l;

            std::istringstream s(valStr);
            double v;
            if (s >> v) {
                if (isValid(v)) {
                    latest = v;
                    records.push_back({ room, v });
                }
                else {
                    Logger::instance().warn("Temp out of range: " + std::to_string(v));
                }
            }
        }
    }

    const std::vector<std::pair<std::string, double>>& getRecords() const {
        return records;
    }
};