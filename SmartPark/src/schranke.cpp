#include "schranke.h"

#include <QDebug>

namespace {
const int WINKEL_OFFEN = 90;
const int WINKEL_ZU = 0;
}

Schranke::Schranke(SchrankenTyp typ)
    : offen(false),
    typ_(typ),
    freigabe_(false),
    winkel_(WINKEL_ZU),
    motor_richtung_(MotorRichtung::Keine),
    anzahl_bewegungen_(0)
{
}

std::string Schranke::getTypText() const
{
    return typ_ == SchrankenTyp::Einfahrt ? "Einfahrtsschranke" : "Ausfahrtsschranke";
}

void Schranke::oeffnen()
{
    if (offen) {
        return;
    }

    offen = true;
    winkel_ = WINKEL_OFFEN;
    motor_richtung_ = MotorRichtung::Auf;
    ++anzahl_bewegungen_;
    qInfo("%s: Motor oeffnet die Schranke.", getTypText().c_str());
}

void Schranke::schliessen()
{
    // eine Freigabe gilt nur fuer eine Durchfahrt
    freigabe_ = false;

    if (!offen) {
        return;
    }

    offen = false;
    winkel_ = WINKEL_ZU;
    motor_richtung_ = MotorRichtung::Zu;
    ++anzahl_bewegungen_;
    qInfo("%s: Motor schliesst die Schranke.", getTypText().c_str());
}

void Schranke::freigabeErteilen()
{
    freigabe_ = true;
    qInfo("%s: Freigabe erteilt.", getTypText().c_str());
}

void Schranke::freigabeEntziehen()
{
    freigabe_ = false;
}

bool Schranke::oeffnenAnfordern()
{
    if (!freigabe_) {
        qWarning("%s: keine Freigabe, Schranke bleibt geschlossen.", getTypText().c_str());
        return false;
    }

    oeffnen();
    return true;
}

void Schranke::schliessenAnfordern()
{
    schliessen();
}

std::string Schranke::getMotorText() const
{
    switch (motor_richtung_) {
    case MotorRichtung::Keine:
        return "Stopp (noch nicht bewegt)";
    case MotorRichtung::Auf:
        return "Stopp (zuletzt: auf)";
    case MotorRichtung::Zu:
        return "Stopp (zuletzt: zu)";
    }
    return "unbekannt";
}
