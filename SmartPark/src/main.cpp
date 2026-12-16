#include "parkhaus.h"
#include "zeitformat.h"

#include <QDebug>

#include <chrono>
#include <stdexcept>
#include <string>

namespace {
using Zeitpunkt = std::chrono::system_clock::time_point;

const char* const KENNZEICHEN = "B-SE 2026";
const int FALSCHER_STELLPLATZ = 7;
const Karte ABGELAUFENE_KARTE = {"5555 5555 5555 4444", 1, 2020, 100.0};
const Karte GUELTIGE_KARTE = {"4111 1111 1111 1111", 12, 2099, 100.0};

void abschnitt(const char* titel)
{
    qInfo("\n========== %s ==========", titel);
}

void hubAnzeigen(const Parkhaus& parkhaus)
{
    qInfo("Anzeigetafel: %s", parkhaus.getVerwaltung().getHub().getAnzeigeText().c_str());
}

const Ticket& einfahren(Parkhaus& parkhaus, Zeitpunkt zeit)
{
    abschnitt("Einfahrt");
    parkhaus.getEinfahrtSensor().setFahrzeugErkannt(true);
    parkhaus.getEinfahrtKamera().fahrzeugErfassen(KENNZEICHEN);
    const Ticket& ticket = parkhaus.getVerwaltung().einfahrtAnfordern(zeit);
    parkhaus.getEinfahrtSensor().setFahrzeugErkannt(false);
    parkhaus.getEinfahrtKamera().fahrzeugEntfernt();
    parkhaus.getVerwaltung().einfahrtAbschliessen();
    hubAnzeigen(parkhaus);
    return ticket;
}

void parken(Parkhaus& parkhaus, int stellplatz, Zeitpunkt zeit)
{
    parkhaus.getPraesenzSensor(stellplatz).setIsPresent(true);
    parkhaus.getStellplatzKamera(stellplatz).fahrzeugErfassen(KENNZEICHEN);
    const ParkErgebnis ergebnis = parkhaus.getVerwaltung().fahrzeugGeparkt(stellplatz, zeit);
    qInfo("Stellplatz %d: %s, LED %s", stellplatz,
          ergebnis == ParkErgebnis::Korrekt ? "richtig geparkt" : "FALSCH geparkt",
          ledFarbeText(parkhaus.getPraesenzSensor(stellplatz).getLEDFarbe()).c_str());
}

void wegfahren(Parkhaus& parkhaus, int stellplatz)
{
    parkhaus.getPraesenzSensor(stellplatz).setIsPresent(false);
    parkhaus.getStellplatzKamera(stellplatz).fahrzeugEntfernt();
    parkhaus.getVerwaltung().fahrzeugAusgeparkt(stellplatz);
}

void ausfahren(Parkhaus& parkhaus, const Ticket& ticket, Zeitpunkt zeit)
{
    abschnitt("Ausfahrt");
    ParkhausVerwaltung& verwaltung = parkhaus.getVerwaltung();
    parkhaus.getAusfahrtSensor().setFahrzeugErkannt(true);
    parkhaus.getAusfahrtKamera().fahrzeugErfassen(KENNZEICHEN);
    const double betrag = verwaltung.ausfahrtTicketPruefen(ticket, zeit);
    qInfo("Zu zahlen: %.2f EUR", betrag);

    for (const Karte& karte : {ABGELAUFENE_KARTE, GUELTIGE_KARTE}) {
        const ZahlungsErgebnis ergebnis = verwaltung.ausfahrtBezahlen(Zahlungsmethode::Kreditkarte, karte);
        qInfo("Karte %02d/%d: %s", karte.ablauf_monat, karte.ablauf_jahr, Zahlung::ergebnisText(ergebnis).c_str());
    }
    parkhaus.getAusfahrtSensor().setFahrzeugErkannt(false);
    parkhaus.getAusfahrtKamera().fahrzeugEntfernt();
    verwaltung.ausfahrtAbschliessen();
    hubAnzeigen(parkhaus);
}

void berichteAusgeben(const Parkhaus& parkhaus)
{
    abschnitt("Berichte");
    for (const Bericht& bericht : parkhaus.getVerwaltung().getBerichtVerwaltung().getBerichte()) {
        qInfo("%s [%s] %s", bericht.getDatum().c_str(), bericht.getFehlerTyp().c_str(),
              bericht.getBeschreibung().c_str());
    }
}
}

int main()
{
    const auto einfahrt_zeit = std::chrono::system_clock::now() - std::chrono::hours(2) - std::chrono::minutes(15);
    const auto ausfahrt_zeit = std::chrono::system_clock::now();

    try {
        Parkhaus parkhaus("SmartPark BHT", "Luxemburger Strasse 10, 13353 Berlin");
        qInfo("%s", parkhaus.zustandsuebersicht().c_str());
        hubAnzeigen(parkhaus);

        const Ticket& ticket = einfahren(parkhaus, einfahrt_zeit);
        const int reserviert = std::stoi(ticket.getZugewiesenerStellplatz());

        abschnitt("Parken");
        parken(parkhaus, FALSCHER_STELLPLATZ, einfahrt_zeit);
        wegfahren(parkhaus, FALSCHER_STELLPLATZ);
        parken(parkhaus, reserviert, einfahrt_zeit);
        wegfahren(parkhaus, reserviert);

        ausfahren(parkhaus, ticket, ausfahrt_zeit);
        berichteAusgeben(parkhaus);
        abschnitt("Zustand am Ende");
        qInfo("%s", parkhaus.zustandsuebersicht().c_str());
    } catch (const std::exception& fehler) {
        qWarning("Szenario abgebrochen: %s", fehler.what());
        return 1;
    }
    return 0;
}
