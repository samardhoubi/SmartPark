#include "naeherungssensor.h"

bool NaeherungSensor::belegungErkennen()
{
    return fahrzeugErkennen();
}

void NaeherungSensor::statusUebermitteln()
{
}

bool NaeherungSensor::fahrzeugErkennen()
{
    return false;
}
