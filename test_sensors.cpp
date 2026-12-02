#include <iostream>
#include <fstream>
#include <sstream>
#include <memory>
#include <cassert>
#include <cstdio>
#include "PHSensor.h"
#include "NO3Sensor.h"
#include "TempSensor.h"
#include "Meter.h"
#include "Properties.h"

int main() {
    std::ofstream fPh("tmp_ph.txt");
    fPh << "6.5\n15.0\n7.2\n";
    fPh.close();

    std::ofstream fNo3("tmp_no3.txt");
    fNo3 << "120.0\n-5.0\n210.5\n";
    fNo3.close();

    std::ofstream fTemp("tmp_temp.txt");
    fTemp << "Kitchen,20.5\nGarage,-2.0\nLiving room,21.4\n";
    fTemp.close();

    std::ofstream fConf("tmp_sensor.conf");
    fConf << "ph_min=4.0\nph_max=9.0\nph_file=tmp_ph.txt\n"
        << "no3_min=0.0\nno3_max=300.0\nno3_file=tmp_no3.txt\n"
        << "temp_min=0.0\ntemp_max=40.0\nsensors_file=tmp_temp.txt\n";
    fConf.close();

    PHSensor ph(4.0, 9.0);
    ph.read_data("tmp_ph.txt");
    std::cout << "PH latest: " << ph.getLatest() << " (oczekiwane 7.2)\n";

    NO3Sensor no3(0.0, 300.0);
    no3.read_data("tmp_no3.txt");
    std::cout << "NO3 latest: " << no3.getLatest() << " (oczekiwane 210.5)\n";

    TempSensor temp(0.0, 40.0);
    temp.read_data("tmp_temp.txt");
    std::cout << "Temp rekordow: " << temp.getRecords().size() << " (oczekiwane 2)\n";

    Properties props;
    props.load("tmp_sensor.conf");
    Meter meter;
    meter.init(props);
    meter.display();

    // Testy jednostkowe dla unique_ptr i operatorow +=, -=, [], <<
    Meter customMeter;
    auto sPh = std::make_unique<PHSensor>(4.0, 9.0);
    auto sTemp = std::make_unique<TempSensor>(0.0, 40.0);
    auto sNo3 = std::make_unique<NO3Sensor>(0.0, 300.0);

    std::ostringstream singleOut;
    singleOut << *sPh;
    assert(singleOut.str() == "pH");

    customMeter += std::move(sPh);
    customMeter += std::move(sTemp);
    customMeter += std::move(sNo3);

    assert(customMeter["pH"] != nullptr);
    assert(customMeter["Temp"] != nullptr);
    assert(customMeter["NO3"] != nullptr);
    assert(customMeter["Brak"] == nullptr);
    assert(customMeter["pH"]->getName() == "pH");

    std::ostringstream meterOut;
    meterOut << customMeter;
    assert(meterOut.str() == "pH\nTemp\nNO3\n");

    customMeter -= "Temp";
    assert(customMeter["Temp"] == nullptr);

    std::ostringstream afterRemoveOut;
    afterRemoveOut << customMeter;
    assert(afterRemoveOut.str() == "pH\nNO3\n");

    std::cout << "Testy operatorow +=, -=, [] oraz << zakonczone sukcesem!\n";

    std::remove("tmp_ph.txt");
    std::remove("tmp_no3.txt");
    std::remove("tmp_temp.txt");
    std::remove("tmp_sensor.conf");

    return 0;
}