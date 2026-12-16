#include "schranke.h"

#include <QDebug>

Schranke::Schranke(SchrankenTyp typ)
    : typ_(typ),
      offen_(false)
{
}

std::string Schranke::getTypText() const
{
    return typ_ == SchrankenTyp::Einfahrt ? "Einfahrt" : "Ausfahrt";
}

void Schranke::oeffnen()
{
    offen_ = true;
    qInfo("Schranke %s geoeffnet.", getTypText().c_str());
}

void Schranke::schliessen()
{
    offen_ = false;
    qInfo("Schranke %s geschlossen.", getTypText().c_str());
}
