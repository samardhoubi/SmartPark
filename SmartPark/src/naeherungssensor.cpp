#include "naeherungssensor.h"
#include "schranke.h"

#include <QDebug>

NaeherungSensor::NaeherungSensor(SensorTyp typ)
    : Sensor(typ),
    schranke_(nullptr)
{
}

bool NaeherungSensor::belegungErkennen()
{
    return fahrzeugErkennen();
}

bool NaeherungSensor::fahrzeugErkennen()
{
    if (!status_) {
        qWarning("%s ist nicht verfuegbar.", getTypText().c_str());
        return false;
    }

    return fahrzeug_vorhanden_;
}

void NaeherungSensor::statusUebermitteln()
{
    if (!status_) {
        qWarning("%s ist nicht verfuegbar.", getTypText().c_str());
        return;
    }

    const bool fahrzeug = fahrzeugErkennen();
    ++anzahl_meldungen_;
    qInfo("%s: %s", getTypText().c_str(), fahrzeug ? "Fahrzeug erkannt" : "Bereich frei");

    if (schranke_ == nullptr) {
        return;
    }

    if (fahrzeug) {
        schranke_->oeffnenAnfordern();
    } else {
        schranke_->schliessenAnfordern();
    }
}
