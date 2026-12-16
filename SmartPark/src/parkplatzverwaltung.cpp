#include "parkplatzverwaltung.h"

#include <QDebug>

#include <algorithm>
#include <stdexcept>

namespace {
const char* statusText(StellplatzStatus status)
{
    switch (status) {
    case StellplatzStatus::Frei:
        return "frei";
    case StellplatzStatus::Reserviert:
        return "reserviert";
    case StellplatzStatus::Belegt:
        return "belegt";
    }
    return "unbekannt";
}
}

ParkplatzVerwaltung::ParkplatzVerwaltung(int anzahl)
    : stellplaetze_(static_cast<std::size_t>(anzahl), Stellplatz{StellplatzStatus::Frei, "", ""})
{
}

int ParkplatzVerwaltung::getAnzahlFreie() const
{
    return static_cast<int>(std::count_if(stellplaetze_.begin(), stellplaetze_.end(),
                                          [](const Stellplatz& platz) {
                                              return platz.status == StellplatzStatus::Frei;
                                          }));
}

StellplatzStatus ParkplatzVerwaltung::getStatus(int nummer) const
{
    return stellplatz(nummer).status;
}

const std::string& ParkplatzVerwaltung::getReserviertFuer(int nummer) const
{
    return stellplatz(nummer).reserviert_fuer;
}

const std::string& ParkplatzVerwaltung::getGeparktesKennzeichen(int nummer) const
{
    return stellplatz(nummer).geparktes_kennzeichen;
}

int ParkplatzVerwaltung::stellplatzZuweisen(const std::string& kennzeichen)
{
    for (int nummer = 1; nummer <= getAnzahl(); ++nummer) {
        Stellplatz& platz = stellplatz(nummer);
        if (platz.status == StellplatzStatus::Frei) {
            platz.status = StellplatzStatus::Reserviert;
            platz.reserviert_fuer = kennzeichen;
            qInfo("Stellplatz %d fuer %s reserviert.", nummer, kennzeichen.c_str());
            return nummer;
        }
    }
    throw std::runtime_error("Keine freien Stellplaetze.");
}

int ParkplatzVerwaltung::stellplatzZuweisen(const std::string& kennzeichen, int wunsch_stellplatz)
{
    Stellplatz& platz = stellplatz(wunsch_stellplatz);
    if (platz.status != StellplatzStatus::Frei) {
        throw std::logic_error("Stellplatz " + std::to_string(wunsch_stellplatz) + " ist nicht frei.");
    }
    platz.status = StellplatzStatus::Reserviert;
    platz.reserviert_fuer = kennzeichen;
    qInfo("Stellplatz %d fuer %s reserviert.", wunsch_stellplatz, kennzeichen.c_str());
    return wunsch_stellplatz;
}

bool ParkplatzVerwaltung::hatReservierung(const std::string& kennzeichen) const
{
    return std::any_of(stellplaetze_.begin(), stellplaetze_.end(),
                       [&kennzeichen](const Stellplatz& platz) {
                           return platz.reserviert_fuer == kennzeichen;
                       });
}

int ParkplatzVerwaltung::reservierterStellplatz(const std::string& kennzeichen) const
{
    for (int nummer = 1; nummer <= getAnzahl(); ++nummer) {
        if (stellplatz(nummer).reserviert_fuer == kennzeichen) {
            return nummer;
        }
    }
    throw std::out_of_range("Keine Reservierung fuer " + kennzeichen + ".");
}

ParkErgebnis ParkplatzVerwaltung::stellplatzBelegen(int nummer, const std::string& kennzeichen)
{
    Stellplatz& platz = stellplatz(nummer);
    if (platz.status == StellplatzStatus::Belegt) {
        throw std::logic_error("Stellplatz " + std::to_string(nummer) + " ist bereits belegt.");
    }

    platz.status = StellplatzStatus::Belegt;
    platz.geparktes_kennzeichen = kennzeichen;

    if (platz.reserviert_fuer == kennzeichen) {
        return ParkErgebnis::Korrekt;
    }
    return hatReservierung(kennzeichen) ? ParkErgebnis::FalscherStellplatz
                                        : ParkErgebnis::OhneReservierung;
}

// Verlaesst ein fremdes Fahrzeug den Platz, bleibt die Reservierung erhalten.
void ParkplatzVerwaltung::stellplatzVerlassen(int nummer)
{
    Stellplatz& platz = stellplatz(nummer);
    if (platz.status != StellplatzStatus::Belegt) {
        throw std::logic_error("Auf Stellplatz " + std::to_string(nummer) + " steht kein Fahrzeug.");
    }
    if (platz.geparktes_kennzeichen == platz.reserviert_fuer) {
        platz.reserviert_fuer.clear();
    }
    platz.geparktes_kennzeichen.clear();
    platz.status = platz.reserviert_fuer.empty() ? StellplatzStatus::Frei
                                                 : StellplatzStatus::Reserviert;
}

void ParkplatzVerwaltung::stellplatzFreigeben(int nummer)
{
    Stellplatz& platz = stellplatz(nummer);
    platz.reserviert_fuer.clear();
    if (platz.status == StellplatzStatus::Reserviert) {
        platz.status = StellplatzStatus::Frei;
    }
    qInfo("Stellplatz %d freigegeben.", nummer);
}

std::string ParkplatzVerwaltung::stellplatzStatusZeigen(int nummer) const
{
    const Stellplatz& platz = stellplatz(nummer);
    std::string text = "Stellplatz " + std::to_string(nummer) + ": " + statusText(platz.status);
    if (platz.status == StellplatzStatus::Belegt) {
        text += " von " + platz.geparktes_kennzeichen;
    }
    if (!platz.reserviert_fuer.empty() && platz.reserviert_fuer != platz.geparktes_kennzeichen) {
        text += (platz.status == StellplatzStatus::Belegt ? ", reserviert fuer " : " fuer ") + platz.reserviert_fuer;
    }
    return text;
}

ParkplatzVerwaltung::Stellplatz& ParkplatzVerwaltung::stellplatz(int nummer)
{
    return const_cast<Stellplatz&>(static_cast<const ParkplatzVerwaltung&>(*this).stellplatz(nummer));
}

// Wirft std::out_of_range bei einer ungueltigen Stellplatznummer.
const ParkplatzVerwaltung::Stellplatz& ParkplatzVerwaltung::stellplatz(int nummer) const
{
    if (nummer < 1 || nummer > getAnzahl()) {
        throw std::out_of_range("Stellplatz " + std::to_string(nummer) + " existiert nicht.");
    }
    return stellplaetze_[static_cast<std::size_t>(nummer - 1)];
}
