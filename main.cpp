#include "Properties.h"
#include "Meter.h"

int main() {
    Properties props;
    props.load("sensor.conf");

    Meter meter;
    meter.init(props);
    meter.display();

    return 0;
}