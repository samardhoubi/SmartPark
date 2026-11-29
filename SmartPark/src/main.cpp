#include "parkhausverwaltung.h"
#include "parkplatzverwaltung.h"
#include "hub.h"
#include "Ticket.h"
#include "TicketAutomat.h"
#include "TicketVerwaltung.h"
#include "QRScanner.h"
#include "praesenzsensor.h"
#include "schranke.h"
#include "zahlung.h"
#include "zahlungsverwaltung.h"
#include "bezahlautomat.h"

#include <iostream>
#include <string>

namespace {
const int ANZAHL_STELLPLAETZE = 5;
const double PARKGEBUEHR = 5.00; // TODO: nach Parkdauer berechnen

void abschnitt(const std::string& titel)
{
    std::cout << "\n========== " << titel << " ==========" << std::endl;
}
}

int main()
{
    std::cout << "SmartPark started." << std::endl;

    // ---- System aufbauen ----
    abschnitt("System starten");

    ParkhausVerwaltung parkhausVerwaltung;
    for (int i = 0; i < ANZAHL_STELLPLAETZE; ++i) {
        parkhausVerwaltung.increaseAnzahl();
    }

    ParkplatzVerwaltung parkplatzVerwaltung;
    HUB hub;
    hub.aktualisieren();

    Schranke einfahrtSchranke;
    Schranke ausfahrtSchranke;
    PraesenzSensor praesenzSensor;

    TicketVerwaltung ticketVerwaltung(parkhausVerwaltung);
    TicketAutomat ticketAutomat(parkhausVerwaltung, einfahrtSchranke, ausfahrtSchranke);
    QRScanner qrScanner(parkhausVerwaltung, praesenzSensor);

    ZahlungsVerwaltung zahlungsVerwaltung;
    Bezahlautomat bezahlautomat(&zahlungsVerwaltung, &ausfahrtSchranke);

    parkhausVerwaltung.updateState();

    // ---- Einfahrt: Ticket ist kostenlos, bezahlt wird erst bei der Ausfahrt ----
    abschnitt("Einfahrt (Ticket kostenlos)");

    if (!parkhausVerwaltung.hasFreeSpot()) {
        parkhausVerwaltung.warnMeldungen();
        return 0;
    }

    const int stellplatz = parkplatzVerwaltung.stellplatzZuweisen();
    ticketVerwaltung.setZielPunkt(std::to_string(stellplatz));
    const Ticket& ticket = ticketVerwaltung.TicketErstellen();
    ticketAutomat.ticketAusgabe(ticket);
    parkhausVerwaltung.decreaseAnzahl();

    einfahrtSchranke.oeffnen();
    std::cout << "Einfahrtsschranke geoeffnet." << std::endl;
    einfahrtSchranke.schliessen();
    std::cout << "Einfahrtsschranke geschlossen." << std::endl;

    parkhausVerwaltung.updateState();

    // ---- Parken ----
    abschnitt("Parken");

    std::cout << "Fahrzeug faehrt zum Stellplatz und parkt." << std::endl;
    qrScanner.belegungEmpfangen(ticket.getZugewiesenerStellplatz());
    qrScanner.QRCodeScan(ticket);
    qrScanner.bestaetigung();
    ticketVerwaltung.TicketStatusPrufen(ticket.getQrCode());

    // ---- Ausfahrt: Fehlerfall, Zahlung wird abgelehnt ----
    abschnitt("Ausfahrt - Fehlerfall: Zahlung ohne Zahlungsmethode");

    Zahlung ungueltigeZahlung(PARKGEBUEHR, "");
    bezahlautomat.kartenzahlungNFCVerarbeiten();
    bezahlautomat.zahlungsbestaetigungSchicken(&ungueltigeZahlung);

    // ---- Ausfahrt: erfolgreiche Zahlung ----
    abschnitt("Ausfahrt - Zahlung per NFC");

    Zahlung zahlung(PARKGEBUEHR, "NFC");
    std::cout << "Zu zahlender Betrag: " << PARKGEBUEHR << " EUR" << std::endl;
    bezahlautomat.kartenzahlungNFCVerarbeiten();

    if (bezahlautomat.zahlungsbestaetigungSchicken(&zahlung)) {
        ticketVerwaltung.ticketEntwerten(ticket.getQrCode());
        parkplatzVerwaltung.stellplatzFreigeben();
        parkhausVerwaltung.increaseAnzahl();

        ausfahrtSchranke.schliessen();
        std::cout << "Ausfahrtsschranke geschlossen." << std::endl;
    }

    parkhausVerwaltung.updateState();

    abschnitt("SmartPark beendet");
    return 0;
}
