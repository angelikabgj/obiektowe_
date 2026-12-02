#pragma once
#include <iostream>
#include <iomanip>
#include <memory>
#include <vector>
#include <string>
#include <utility>
#include "Properties.h"
#include "Sensor.h"
#include "PHSensor.h"
#include "NO3Sensor.h"
#include "TempSensor.h"

class Meter {
    std::vector<std::unique_ptr<Sensor>> sensors;
    std::string phFile = "ph_measurements.txt";
    std::string no3File = "no3_measurements.txt";
    std::string sensorsFile = "sensors.txt";

public:
    Meter& operator+=(std::unique_ptr<Sensor> sensor) {
        if (sensor) {
            sensors.push_back(std::move(sensor));
        }
        return *this;
    }

    Meter& operator-=(const std::string& name) {
        for (auto it = sensors.begin(); it != sensors.end(); ++it) {
            if (*it && (*it)->getName() == name) {
                sensors.erase(it);
                break;
            }
        }
        return *this;
    }

    Sensor* operator[](const std::string& name) const {
        for (const auto& s : sensors) {
            if (s && s->getName() == name) {
                return s.get();
            }
        }
        return nullptr;
    }

    friend std::ostream& operator<<(std::ostream& os, const Meter& meter) {
        for (const auto& s : meter.sensors) {
            if (s) {
                os << *s << '\n';
            }
        }
        return os;
    }

    void init(const Properties& p) {
        phFile = p.get("ph_file", "ph_measurements.txt");
        no3File = p.get("no3_file", "no3_measurements.txt");
        sensorsFile = p.get("sensors_file", "sensors.txt");

        sensors.clear();
        *this += std::make_unique<PHSensor>(p.getDouble("ph_min", 4.0), p.getDouble("ph_max", 9.0));
        *this += std::make_unique<NO3Sensor>(p.getDouble("no3_min", 0.0), p.getDouble("no3_max", 300.0));
        *this += std::make_unique<TempSensor>(p.getDouble("temp_min", 0.0), p.getDouble("temp_max", 40.0));

        if (Sensor* phPtr = (*this)["pH"]) {
            phPtr->read_data(phFile);
        }
        if (Sensor* no3Ptr = (*this)["NO3"]) {
            no3Ptr->read_data(no3File);
        }
        if (Sensor* tempPtr = (*this)["Temp"]) {
            tempPtr->read_data(sensorsFile);
        }
    }

    void display() const {
        const TempSensor* tempPtr = dynamic_cast<const TempSensor*>((*this)["Temp"]);
        const Sensor* phPtr = (*this)["pH"];
        const Sensor* no3Ptr = (*this)["NO3"];

        if (!tempPtr) {
            std::cout << "Brak sensora Temp\n";
            return;
        }

        const auto& recs = tempPtr->getRecords();
        std::cout << "Wczytano " << recs.size() << " sensorow\n";
        std::cout << "Lp. | Nazwa sensora   | Temperatura |\n";
        std::cout << "----+-----------------+-------------+\n";

        int lp = 1;
        for (const auto& r : recs) {
            std::cout << std::setw(3) << lp++ << " | "
                << std::setw(15) << std::left << r.first << " | "
                << std::setw(11) << std::right << r.second << " |\n";
        }
        if (phPtr) {
            std::cout << "\nOstatni pomiar pH: " << phPtr->getLatest() << "\n";
        }
        if (no3Ptr) {
            std::cout << "Ostatni pomiar NO3: " << no3Ptr->getLatest() << "\n";
        }
    }
};