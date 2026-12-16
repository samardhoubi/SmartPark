#include "hub.h"
#include "parkhausverwaltung.h"

#include <QDebug>

HUB::HUB(const ParkhausVerwaltung& parkhaus_verwaltung)
    : aktiv_(false),
      parkhaus_verwaltung_(parkhaus_verwaltung),
      anzeige_text_("")
{
}

void HUB::aktualisieren()
{
    aktiv_ = true;
    const int frei = parkhaus_verwaltung_.getAnzahlFreiePlaetze();
    anzeige_text_ = frei > 0 ? "FREI " + std::to_string(frei) : "BESETZT";
    qInfo("HUB: Anzeige \"%s\".", anzeige_text_.c_str());
}
