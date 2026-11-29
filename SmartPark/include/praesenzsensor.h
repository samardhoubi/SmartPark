#ifndef PRAESENZSENSOR_H
#define PRAESENZSENSOR_H

#include "sensor.h"

class PraesenzSensor : public Sensor
{
public:
    bool belegungErkennen() override;
    void statusUebermitteln() override;
};

#endif // PRAESENZSENSOR_H
