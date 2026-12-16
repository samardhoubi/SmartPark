#include "sensor.h"

Sensor::Sensor(SensorTyp typ)
    : status_(true),
    typ_(typ),
    fahrzeug_vorhanden_(false),
    anzahl_meldungen_(0)
{
}

std::string Sensor::getTypText() const
{
    switch (typ_) {
    case SensorTyp::Praesenz:
        return "Praesenzsensor";
    case SensorTyp::NaeherungEinfahrt:
        return "Naeherungssensor (Einfahrt)";
    case SensorTyp::NaeherungAusfahrt:
        return "Naeherungssensor (Ausfahrt)";
    }
    return "unbekannt";
}
