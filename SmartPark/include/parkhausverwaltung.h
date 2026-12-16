#ifndef PARKHAUSVERWALTUNG_H
#define PARKHAUSVERWALTUNG_H

#include "TicketVerwaltung.h"
#include "berichtverwaltung.h"
#include "hub.h"
#include "parkplatzverwaltung.h"
#include "zahlung.h"
#include "zahlungsverwaltung.h"

#include <chrono>
#include <string>

class Parkhaus;

// Steuerungssoftware des Parkhauses: steuert Einfahrt, Parken und Ausfahrt.
class ParkhausVerwaltung {
private:
    using Zeitpunkt = std::chrono::system_clock::time_point;

    Parkhaus& parkhaus_;
    int anzahl_freie_plaetze_;
    TicketVerwaltung ticket_verwaltung_;
    ParkplatzVerwaltung parkplatz_verwaltung_;
    ZahlungsVerwaltung zahlungs_verwaltung_;
    BerichtVerwaltung bericht_verwaltung_;
    HUB hub_;

    std::string ausfahrt_qr_code_;
    double ausfahrt_betrag_;
    Zeitpunkt ausfahrt_zeit_;

    std::string einfahrtKennzeichenLesen(Zeitpunkt zeitpunkt);
    const Ticket& ticketMitReservierungErstellen(const std::string& kennzeichen, Zeitpunkt zeitpunkt,
                                                 int wunsch_stellplatz);
    void kennzeichenAnAusfahrtPruefen(const Ticket& ticket);
    void ausfahrtAbrechnen();
    void stellplatzLEDAktualisieren(int stellplatz);
    void berichtAnlegen(const std::string& fehler_typ, const std::string& beschreibung, Zeitpunkt zeitpunkt);

public:
    ParkhausVerwaltung(Parkhaus& parkhaus, int anzahl_stellplaetze);
    ParkhausVerwaltung(const ParkhausVerwaltung&) = delete;
    ParkhausVerwaltung& operator=(const ParkhausVerwaltung&) = delete;

    bool hasFreeSpot() const;
    void warnMeldungen() const;
    void increaseAnzahl();
    void decreaseAnzahl();
    void updateState();
    int getAnzahlFreiePlaetze() const { return anzahl_freie_plaetze_; }

    static constexpr int KLEINSTER_FREIER = 0;

    const Ticket& einfahrtAnfordern(Zeitpunkt zeitpunkt, int wunsch_stellplatz = KLEINSTER_FREIER);
    bool einfahrtAbschliessen();

    ParkErgebnis fahrzeugGeparkt(int stellplatz, Zeitpunkt zeitpunkt);
    void fahrzeugAusgeparkt(int stellplatz);

    double ausfahrtTicketPruefen(const Ticket& ticket, Zeitpunkt zeitpunkt);
    ZahlungsErgebnis ausfahrtBezahlen(Zahlungsmethode methode, const Karte& karte);
    bool ausfahrtAbschliessen();
    bool hatOffeneAusfahrt() const { return !ausfahrt_qr_code_.empty(); }
    double getAusfahrtBetrag() const { return ausfahrt_betrag_; }

    TicketVerwaltung& getTicketVerwaltung() { return ticket_verwaltung_; }
    const TicketVerwaltung& getTicketVerwaltung() const { return ticket_verwaltung_; }
    const ParkplatzVerwaltung& getParkplatzVerwaltung() const { return parkplatz_verwaltung_; }
    ZahlungsVerwaltung& getZahlungsVerwaltung() { return zahlungs_verwaltung_; }
    const ZahlungsVerwaltung& getZahlungsVerwaltung() const { return zahlungs_verwaltung_; }
    BerichtVerwaltung& getBerichtVerwaltung() { return bericht_verwaltung_; }
    const BerichtVerwaltung& getBerichtVerwaltung() const { return bericht_verwaltung_; }
    const HUB& getHub() const { return hub_; }
};

#endif // PARKHAUSVERWALTUNG_H
