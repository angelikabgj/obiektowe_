#pragma once
#include <iostream>
#include <iomanip>
#include "Properties.h"
#include "PHSensor.h"
#include "NO3Sensor.h"
#include "TempSensor.h"

class Meter {
    PHSensor ph;
    NO3Sensor no3;
    TempSensor temp;
public:
    void init(const Properties& p) {
        ph = PHSensor(p.getDouble("ph_min", 4.0), p.getDouble("ph_max", 9.0));
        no3 = NO3Sensor(p.getDouble("no3_min", 0.0), p.getDouble("no3_max", 300.0));
        temp = TempSensor(p.getDouble("temp_min", 0.0), p.getDouble("temp_max", 40.0));

        ph.read_data(p.get("ph_file", "ph_measurements.txt"));
        no3.read_data(p.get("no3_file", "no3_measurements.txt"));
        temp.read_data(p.get("sensors_file", "sensors.txt"));
    }

    void display() const {
        const auto& recs = temp.getRecords();
        std::cout << "Wczytano " << recs.size() << " sensorow\n";
        std::cout << "Lp. | Nazwa sensora   | Temperatura |\n";
        std::cout << "----+-----------------+-------------+\n";

        int lp = 1;
        for (const auto& r : recs) {
            std::cout << std::setw(3) << lp++ << " | "
                << std::setw(15) << std::left << r.first << " | "
                << std::setw(11) << std::right << r.second << " |\n";
        }
        std::cout << "\nOstatni pomiar pH: " << ph.getLatest() << "\n";
        std::cout << "Ostatni pomiar NO3: " << no3.getLatest() << "\n";
    }
};