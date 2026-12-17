
#include "RoutenPlanung.h"
#include "Ticket.h"

#include <QDebug>

#include <charconv>
#include <climits>
#include <cstdlib>
#include <functional>
#include <queue>
#include <utility>
#include <vector>

namespace {

const std::vector<std::vector<std::string>> GRUNDRISSE = {
    {
        "E........R",
        "A.........",
        ".PPPP.PPPP",
        "..........",
        ".PPPP.PPPP",
        "..........",
    },
    {
        ".........R",
        ".PPPP.PPPP",
        "..........",
        ".PPPP.PPPP",
        "..........",
        "..........",
    },
    {
        ".........R",
        ".PPPP.PPPP",
        "..........",
        ".PPPP.PPPP",
        "..........",
        "..........",
    },
};

const char EINFAHRT = 'E';
const char AUSGANG = 'A';
const char RAMPE = 'R';
const char STELLPLATZ = 'P';

using Feld = RoutenPlanung::Feld;

struct Richtung {
    Feld schritt;
    const char* name;
};

const Richtung RICHTUNGEN[] = {
    {{0, 0, 1}, "rechts"},
    {{0, 1, 0}, "unten"},
    {{0, 0, -1}, "links"},
    {{0, -1, 0}, "oben"},
    {{1, 0, 0}, "Rampe hoch"},
    {{-1, 0, 0}, "Rampe runter"},
    };

const int EBENEN = static_cast<int>(GRUNDRISSE.size());
const int HOEHE = static_cast<int>(GRUNDRISSE.front().size());
const int BREITE = static_cast<int>(GRUNDRISSE.front().front().size());

char zeichenAn(const Feld& feld)
{
    return GRUNDRISSE[feld.ebene][feld.zeile][feld.spalte];
}

int index(const Feld& feld)
{
    return (feld.ebene * HOEHE + feld.zeile) * BREITE + feld.spalte;
}

Feld feldAusIndex(int index)
{
    return {
        index / (HOEHE * BREITE),
        (index / BREITE) % HOEHE,
        index % BREITE
    };
}

int schaetzung(const Feld& von, const Feld& nach)
{
    return std::abs(von.ebene - nach.ebene)
    + std::abs(von.zeile - nach.zeile)
        + std::abs(von.spalte - nach.spalte);
}

bool istImGrundriss(const Feld& feld)
{
    return feld.ebene >= 0 && feld.ebene < EBENEN
           && feld.zeile >= 0 && feld.zeile < HOEHE
           && feld.spalte >= 0 && feld.spalte < BREITE;
}

bool istBefahrbar(const Feld& feld, const Feld& ziel)
{
    if (!istImGrundriss(feld)) {
        return false;
    }

    return feld == ziel || zeichenAn(feld) != STELLPLATZ;
}

bool istErlaubterSchritt(
    const Feld& von,
    const Richtung& richtung,
    const Feld& nach)
{
    if (richtung.schritt.ebene == 0) {
        return true;
    }

    return zeichenAn(von) == RAMPE
           && zeichenAn(nach) == RAMPE;
}

bool feldSuchen(char zeichen, int nummer, Feld& gefunden)
{
    int zaehler = 0;

    for (int ebene = 0; ebene < EBENEN; ++ebene) {
        for (int zeile = 0; zeile < HOEHE; ++zeile) {
            for (int spalte = 0; spalte < BREITE; ++spalte) {
                if (GRUNDRISSE[ebene][zeile][spalte] == zeichen
                    && ++zaehler == nummer) {
                    gefunden = {ebene, zeile, spalte};
                    return true;
                }
            }
        }
    }

    return false;
}

bool stellplatzNummerLesen(
    const std::string& text,
    int& nummer)
{
    const char* ende = text.data() + text.size();
    const auto ergebnis = std::from_chars(
        text.data(), ende, nummer);

    return !text.empty()
           && ergebnis.ec == std::errc()
           && ergebnis.ptr == ende;
}

std::vector<Feld> pfadZusammensetzen(
    const std::vector<int>& vorgaenger,
    int ziel_index)
{
    std::vector<Feld> pfad;

    for (int aktuell = ziel_index;
         aktuell != -1;
         aktuell = vorgaenger[aktuell]) {

        pfad.insert(
            pfad.begin(),
            feldAusIndex(aktuell));
    }

    return pfad;
}

// A*-Algorithmus
// einfahrtSperren = true: Feld E darf nicht betreten werden.
std::vector<Feld> aStern(
    const Feld& start,
    const Feld& ziel,
    bool einfahrtSperren)
{
    using Eintrag = std::pair<int, int>;

    std::priority_queue<
        Eintrag,
        std::vector<Eintrag>,
        std::greater<Eintrag>> offen;

    const std::size_t anzahl_felder =
        static_cast<std::size_t>(EBENEN) * HOEHE * BREITE;

    std::vector<int> kosten(anzahl_felder, INT_MAX);
    std::vector<int> vorgaenger(anzahl_felder, -1);

    kosten[index(start)] = 0;

    offen.push({
        schaetzung(start, ziel),
        index(start)
    });

    while (!offen.empty()) {

        const Feld aktuell =
            feldAusIndex(offen.top().second);

        offen.pop();

        if (aktuell == ziel) {
            return pfadZusammensetzen(
                vorgaenger,
                index(ziel));
        }

        for (const Richtung& richtung : RICHTUNGEN) {

            const Feld nachbar = {
                aktuell.ebene + richtung.schritt.ebene,
                aktuell.zeile + richtung.schritt.zeile,
                aktuell.spalte + richtung.schritt.spalte
            };

            // Ungueltige oder nicht befahrbare Felder ueberspringen.
            if (!istBefahrbar(nachbar, ziel)) {
                continue;
            }

            // Bei der Ausfahrtsroute E nicht betreten.
            if (einfahrtSperren
                && zeichenAn(nachbar) == EINFAHRT) {
                continue;
            }

            // Bei der Einfahrtsroute A (Ausgang) nicht betreten.
            if (!einfahrtSperren
                && zeichenAn(nachbar) == AUSGANG) {
                continue;
            }

            if (!istErlaubterSchritt(
                    aktuell, richtung, nachbar)) {
                continue;
            }

            const int neue_kosten =
                kosten[index(aktuell)] + 1;

            if (neue_kosten < kosten[index(nachbar)]) {

                kosten[index(nachbar)] = neue_kosten;

                vorgaenger[index(nachbar)] =
                    index(aktuell);

                offen.push({
                    neue_kosten + schaetzung(nachbar, ziel),
                    index(nachbar)
                });
            }
        }
    }

    return {};
}

const Richtung& richtungZwischen(
    const Feld& von,
    const Feld& nach)
{
    for (const Richtung& richtung : RICHTUNGEN) {

        if (von.ebene + richtung.schritt.ebene == nach.ebene
            && von.zeile + richtung.schritt.zeile == nach.zeile
            && von.spalte + richtung.schritt.spalte == nach.spalte) {

            return richtung;
        }
    }

    return RICHTUNGEN[0];
}

std::string pfadAlsText(
    const std::vector<Feld>& pfad,
    const std::string& stellplatz)
{
    std::string text = "Einfahrt";

    std::size_t i = 1;

    while (i < pfad.size()) {

        const Richtung& richtung =
            richtungZwischen(pfad[i - 1], pfad[i]);

        int anzahl = 0;

        while (i < pfad.size()
               && &richtung == &richtungZwischen(
                      pfad[i - 1], pfad[i])) {

            ++anzahl;
            ++i;
        }

        if (richtung.schritt.ebene != 0) {

            text += " -> "
                    + std::string(richtung.name)
                    + " zu Ebene "
                    + std::to_string(pfad[i - 1].ebene);

        } else {

            text += " -> "
                    + std::to_string(anzahl)
                    + "x "
                    + richtung.name;
        }
    }

    return text + " -> Stellplatz " + stellplatz;
}

int stellplaetzeProEbene()
{
    int anzahl = 0;

    for (const std::string& zeile : GRUNDRISSE.front()) {
        for (char zeichen : zeile) {
            if (zeichen == STELLPLATZ) {
                ++anzahl;
            }
        }
    }

    return anzahl;
}

} // namespace

RoutenPlanung::RoutenPlanung(const Ticket& ticket)
    : route_(""),
    pfad_{},
    ticket_(ticket)
{
}

// Route: Einfahrt E -> zugewiesener Stellplatz
bool RoutenPlanung::routeBerechnen()
{
    route_.clear();
    pfad_.clear();

    const std::string& stellplatz =
        ticket_.getZugewiesenerStellplatz();

    int nummer = 0;

    Feld start{};
    Feld ziel{};

    if (!stellplatzNummerLesen(stellplatz, nummer)
        || !feldSuchen(EINFAHRT, 1, start)
        || !feldSuchen(STELLPLATZ, nummer, ziel)) {

        qWarning(
            "RoutenPlanung: Stellplatz '%s' existiert nicht.",
            stellplatz.c_str());

        return false;
    }

    // E darf als Startpunkt verwendet werden.
    std::vector<Feld> pfad = aStern(start, ziel, false);

    if (pfad.empty()) {

        qWarning(
            "RoutenPlanung: Keine Route zu Stellplatz %s gefunden.",
            stellplatz.c_str());

        return false;
    }

    route_ = pfadAlsText(pfad, stellplatz);
    pfad_ = std::move(pfad);

    return true;
}

// Route: aktueller Stellplatz -> Ausgang A
// E darf auf diesem Weg NICHT betreten werden.
bool RoutenPlanung::routeZurAusfahrtBerechnen(int stellplatz)
{
    route_.clear();
    pfad_.clear();

    Feld start{};
    Feld ziel{};

    if (!feldSuchen(STELLPLATZ, stellplatz, start)
        || !feldSuchen(AUSGANG, 1, ziel)) {

        qWarning(
            "RoutenPlanung: Stellplatz oder Ausgang nicht gefunden.");

        return false;
    }

    // true = Einfahrt E als Zwischenfeld sperren.
    std::vector<Feld> pfad = aStern(start, ziel, true);

    if (pfad.empty()) {

        qWarning(
            "RoutenPlanung: Keine Route zum Ausgang gefunden.");

        return false;
    }

    route_ = "Stellplatz "
             + std::to_string(stellplatz)
             + " -> Ausgang";

    pfad_ = std::move(pfad);

    return true;
}

std::string RoutenPlanung::routeAnzeigen() const
{
    if (route_.empty()) {
        qInfo("Es wurde noch keine Route berechnet.");
    } else {
        qInfo("Berechnete Route: %s", route_.c_str());
    }

    return route_;
}

int RoutenPlanung::getAnzahlEbenen()
{
    return EBENEN;
}

const std::vector<std::string>&
RoutenPlanung::getGrundriss(int ebene)
{
    return GRUNDRISSE.at(ebene);
}

int RoutenPlanung::getAnzahlStellplaetze()
{
    return EBENEN * stellplaetzeProEbene();
}

int RoutenPlanung::ebeneVonStellplatz(
    const std::string& stellplatz)
{
    int nummer = 0;

    if (!stellplatzNummerLesen(stellplatz, nummer)
        || nummer < 1
        || nummer > getAnzahlStellplaetze()) {

        return -1;
    }

    return (nummer - 1) / stellplaetzeProEbene();
}
