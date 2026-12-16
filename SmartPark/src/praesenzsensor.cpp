#include "praesenzsensor.h"

#include <QDebug>

PraesenzSensor::PraesenzSensor(int id, int ebene, const std::string& bereich)
    : Sensor("Praesenzsensor"),
      id_(id),
      is_present_(false),
      ebene_(ebene),
      bereich_(bereich),
      led_farbe_(LEDFarbe::Aus),
      alarm_aktiv_(false)
{
}

bool PraesenzSensor::belegungErkennen() const
{
    return getStatus() && is_present_;
}

std::string PraesenzSensor::statusUebermitteln() const
{
    const std::string status = "Stellplatz " + std::to_string(id_) + " (Ebene " + std::to_string(ebene_) + ", "
                               + bereich_ + "): " + (belegungErkennen() ? "belegt" : "frei") + ", LED "
                               + ledFarbeText(led_farbe_) + (LEDBlinkt() ? " (blinkt)" : "");
    qInfo("%s", status.c_str());
    return status;
}

bool PraesenzSensor::SignalUndInfosSenden() const
{
    if (!belegungErkennen()) {
        return false;
    }
    qInfo("PraesenzSensor: Fahrzeug auf Stellplatz %d erkannt (Ebene %d, %s).",
          id_, ebene_, bereich_.c_str());
    return true;
}

void PraesenzSensor::LEDLeuchtet(LEDFarbe farbe)
{
    led_farbe_ = farbe;
}

void PraesenzSensor::alarmAusloesen()
{
    alarm_aktiv_ = true;
    led_farbe_ = LEDFarbe::Rot;
    qWarning("Stellplatz %d: Alarm - Fahrzeug steht auf einem fremden Stellplatz.", id_);
}

void PraesenzSensor::alarmBeenden()
{
    alarm_aktiv_ = false;
}
