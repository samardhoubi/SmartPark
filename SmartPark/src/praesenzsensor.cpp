#include "praesenzsensor.h"

#include <QDebug>

PraesenzSensor::PraesenzSensor(int stellplatz)
    : Sensor(SensorTyp::Praesenz),
    stellplatz_(stellplatz),
    empfaenger_()
{
}

bool PraesenzSensor::belegungErkennen()
{
    if (!status_) {
        qWarning("Praesenzsensor (Stellplatz %d) ist nicht verfuegbar.", stellplatz_);
        return false;
    }

    return fahrzeug_vorhanden_;
}

void PraesenzSensor::statusUebermitteln()
{
    if (!status_) {
        qWarning("Praesenzsensor (Stellplatz %d) ist nicht verfuegbar.", stellplatz_);
        return;
    }

    const bool belegt = belegungErkennen();
    ++anzahl_meldungen_;
    qInfo("Praesenzsensor Stellplatz %d: %s", stellplatz_, belegt ? "belegt" : "frei");

    if (empfaenger_) {
        empfaenger_(stellplatz_, belegt);
    }
}
