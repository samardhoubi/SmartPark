#ifndef NAEHERUNGSSENSOR_H
#define NAEHERUNGSSENSOR_H

#include "sensor.h"

class NaeherungSensor : public Sensor
{
public:
    bool belegungErkennen() override;
    void statusUebermitteln() override;

    bool fahrzeugErkennen();
};

#endif // NAEHERUNGSSENSOR_H
