#include "naeherungssensor.h"

#include <QDebug>

NaeherungSensor::NaeherungSensor(const std::string& standort)
    : Sensor("Naeherungssensor"),
      standort_(standort),
      fahrzeug_erkannt_(false)
{
}

bool NaeherungSensor::fahrzeugErkennen() const
{
    return getStatus() && fahrzeug_erkannt_;
}

bool NaeherungSensor::belegungErkennen() const
{
    return fahrzeugErkennen();
}

std::string NaeherungSensor::statusUebermitteln() const
{
    const std::string status = "Naeherungssensor " + standort_ + ": "
                               + (fahrzeugErkennen() ? "Fahrzeug erkannt" : "kein Fahrzeug");
    qInfo("%s", status.c_str());
    return status;
}
