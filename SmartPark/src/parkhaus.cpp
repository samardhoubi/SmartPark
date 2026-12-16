#include "parkhaus.h"
#include "RoutenPlanung.h"

#include <QDebug>

namespace {
const int PLAETZE_PRO_REIHE = 4;

std::string bereichVonStellplatz(int stellplatz, int plaetze_pro_ebene)
{
    const int reihe = ((stellplatz - 1) % plaetze_pro_ebene) / PLAETZE_PRO_REIHE;
    return std::string("Reihe ") + static_cast<char>('A' + reihe);
}
}

Parkhaus::Parkhaus(const std::string& name, const std::string& adresse)
    : name_(name),
      ebenen_anzahl_(RoutenPlanung::getAnzahlEbenen()),
      adresse_(adresse),
      verwaltung_(*this, RoutenPlanung::getAnzahlStellplaetze()),
      einfahrt_schranke_(SchrankenTyp::Einfahrt),
      ausfahrt_schranke_(SchrankenTyp::Ausfahrt),
      einfahrt_sensor_("Einfahrt"),
      ausfahrt_sensor_("Ausfahrt"),
      einfahrt_schliess_sensor_("Einfahrt hinter der Schranke"),
      ausfahrt_schliess_sensor_("Ausfahrt hinter der Schranke"),
      einfahrt_kamera_("Einfahrt"),
      ausfahrt_kamera_("Ausfahrt"),
      praesenz_sensoren_{},
      stellplatz_kameras_{},
      ticket_automat_(einfahrt_schranke_),
      qr_scanner_(verwaltung_.getTicketVerwaltung()),
      bezahlautomat_(verwaltung_.getZahlungsVerwaltung(), ausfahrt_schranke_)
{
    const int anzahl = RoutenPlanung::getAnzahlStellplaetze();
    const int plaetze_pro_ebene = anzahl / ebenen_anzahl_;
    for (int stellplatz = 1; stellplatz <= anzahl; ++stellplatz) {
        const int ebene = RoutenPlanung::ebeneVonStellplatz(std::to_string(stellplatz));
        praesenz_sensoren_.emplace_back(stellplatz, ebene, bereichVonStellplatz(stellplatz, plaetze_pro_ebene));
        stellplatz_kameras_.emplace_back("Stellplatz " + std::to_string(stellplatz));
    }
}

std::string Parkhaus::zustandsuebersicht() const
{
    return "Parkhaus " + name_ + ", " + adresse_ + "\n"
           + "Ebenen: " + std::to_string(ebenen_anzahl_) + ", Stellplaetze: "
           + std::to_string(praesenz_sensoren_.size()) + ", frei: "
           + std::to_string(verwaltung_.getAnzahlFreiePlaetze()) + "\n"
           + "Schranken: Einfahrt " + (einfahrt_schranke_.istOffen() ? "offen" : "zu") + ", Ausfahrt "
           + (ausfahrt_schranke_.istOffen() ? "offen" : "zu");
}

PraesenzSensor& Parkhaus::getPraesenzSensor(int stellplatz)
{
    return praesenz_sensoren_.at(static_cast<std::size_t>(stellplatz - 1));
}

Kamera& Parkhaus::getStellplatzKamera(int stellplatz)
{
    return stellplatz_kameras_.at(static_cast<std::size_t>(stellplatz - 1));
}
