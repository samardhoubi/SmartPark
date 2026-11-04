#ifndef SENSOR_H
#define SENSOR_H

class Sensor
{
public:
    virtual bool belegungErkennen() = 0;
    virtual void statusUebermitteln() = 0;
};

#endif // SENSOR_H
