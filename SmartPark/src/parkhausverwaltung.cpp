#include "parkhausverwaltung.h"
#include "bezahlautomat.h"
#include "parkhaus.h"
#include "zeitformat.h"

#include <QDebug>

#include <stdexcept>

ParkhausVerwaltung::ParkhausVerwaltung(Parkhaus& parkhaus, int anzahl_stellplaetze)
    : parkhaus_(parkhaus),
    anzahl_freie_plaetze_(anzahl_stellplaetze),
    ticket_verwaltung_(),
    parkplatz_verwaltung_(anzahl_stellplaetze),
    zahlungs_verwaltung_(),
    bericht_verwaltung_(),
    hub_(*this),
    ausfahrt_qr_code_(""),
    ausfahrt_betrag_(0.0),
    ausfahrt_zeit_()
{
    updateState();
}

bool ParkhausVerwaltung::hasFreeSpot() const
{
    return anzahl_freie_plaetze_ > 0;
}

void ParkhausVerwaltung::warnMeldungen() const
{
    if (!hasFreeSpot()) {
        qWarning("Warnung: Keine freien Stellplaetze.");
    }
}

void ParkhausVerwaltung::increaseAnzahl()
{
    ++anzahl_freie_plaetze_;
    updateState();
}

void ParkhausVerwaltung::decreaseAnzahl()
{
    if (anzahl_freie_plaetze_ > 0) {
        --anzahl_freie_plaetze_;
        updateState();
    }
}

// Neuer Zustand an den HUB (Anzeigetafel), siehe Hauptablauf 11.1.
void ParkhausVerwaltung::updateState()
{
    hub_.aktualisieren();
    qInfo("Freie Stellplaetze: %d", anzahl_freie_plaetze_);
}

const Ticket& ParkhausVerwaltung::einfahrtAnfordern(Zeitpunkt zeitpunkt, int wunsch_stellplatz)
{
    parkhaus_.getEinfahrtSensor().statusUebermitteln();
    if (!parkhaus_.getEinfahrtSensor().fahrzeugErkennen()) {
        throw std::runtime_error("Kein Fahrzeug an der Einfahrt.");
    }
    if (!parkhaus_.getTicketAutomat().getStatus()) {
        throw std::runtime_error("Ticketautomat ausser Betrieb.");
    }

    const std::string kennzeichen = einfahrtKennzeichenLesen(zeitpunkt);
    if (ticket_verwaltung_.hatGueltigesTicket(kennzeichen)) {
        throw std::runtime_error("Fahrzeug " + kennzeichen + " ist bereits im Parkhaus.");
    }
    if (!hasFreeSpot()) {
        warnMeldungen();
        throw std::runtime_error("Parkhaus voll.");
    }

    const Ticket& ticket = ticketMitReservierungErstellen(kennzeichen, zeitpunkt, wunsch_stellplatz);
    parkhaus_.getTicketAutomat().ticketAusgabe(ticket);
    return ticket;
}

// Schliesst erst, wenn beide Schleifen frei sind (Referenzdiagramm 11.2).
bool ParkhausVerwaltung::einfahrtAbschliessen()
{
    if (parkhaus_.getEinfahrtSensor().fahrzeugErkennen() || parkhaus_.getEinfahrtSchliessSensor().fahrzeugErkennen()) {
        qInfo("Schranke Einfahrt bleibt offen: Fahrzeug im Schrankenbereich.");
        return false;
    }
    parkhaus_.getEinfahrtSchranke().schliessen();
    return true;
}

std::string ParkhausVerwaltung::einfahrtKennzeichenLesen(Zeitpunkt zeitpunkt)
{
    try {
        return parkhaus_.getEinfahrtKamera().kennzeichenErkennen();
    } catch (const std::runtime_error& fehler) {
        berichtAnlegen("Kennzeichen nicht lesbar", fehler.what(), zeitpunkt);
        throw;
    }
}

const Ticket& ParkhausVerwaltung::ticketMitReservierungErstellen(const std::string& kennzeichen,
                                                                 Zeitpunkt zeitpunkt, int wunsch_stellplatz)
{
    const int stellplatz = wunsch_stellplatz == KLEINSTER_FREIER
                               ? parkplatz_verwaltung_.stellplatzZuweisen(kennzeichen)
                               : parkplatz_verwaltung_.stellplatzZuweisen(kennzeichen, wunsch_stellplatz);
    decreaseAnzahl();
    try {
        ticket_verwaltung_.setZielPunkt(std::to_string(stellplatz));
        const Ticket& ticket = ticket_verwaltung_.TicketErstellen(kennzeichen, zeitpunkt);
        stellplatzLEDAktualisieren(stellplatz);
        return ticket;
    } catch (const std::runtime_error&) {
        parkplatz_verwaltung_.stellplatzFreigeben(stellplatz);
        increaseAnzahl();
        throw;
    }
}

// Auf einem fremden Stellplatz: Alarm (LED blinkt rot) und Bericht "Falschparker".
ParkErgebnis ParkhausVerwaltung::fahrzeugGeparkt(int stellplatz, Zeitpunkt zeitpunkt)
{
    PraesenzSensor& sensor = parkhaus_.getPraesenzSensor(stellplatz);
    if (!sensor.SignalUndInfosSenden()) {
        throw std::logic_error("Kein Fahrzeug auf Stellplatz " + std::to_string(stellplatz) + ".");
    }
    const std::string kennzeichen = parkhaus_.getStellplatzKamera(stellplatz).kennzeichenErkennen();

    const bool war_frei = parkplatz_verwaltung_.getStatus(stellplatz) == StellplatzStatus::Frei;
    const ParkErgebnis ergebnis = parkplatz_verwaltung_.stellplatzBelegen(stellplatz, kennzeichen);
    if (war_frei) {
        decreaseAnzahl();
    }
    stellplatzLEDAktualisieren(stellplatz);
    sensor.statusUebermitteln();

    if (ergebnis == ParkErgebnis::Korrekt) {
        qInfo("Fahrzeug %s steht korrekt auf Stellplatz %d.", kennzeichen.c_str(), stellplatz);
        return ergebnis;
    }

    sensor.alarmAusloesen();
    const std::string soll = ergebnis == ParkErgebnis::FalscherStellplatz
                                 ? "reserviert ist Stellplatz "
                                       + std::to_string(parkplatz_verwaltung_.reservierterStellplatz(kennzeichen))
                                 : "ohne Reservierung";
    berichtAnlegen("Falschparker", "Fahrzeug " + kennzeichen + " steht auf Stellplatz "
                                       + std::to_string(stellplatz) + ", " + soll + ".",
                   zeitpunkt);
    return ergebnis;
}

void ParkhausVerwaltung::fahrzeugAusgeparkt(int stellplatz)
{
    PraesenzSensor& sensor = parkhaus_.getPraesenzSensor(stellplatz);
    if (sensor.belegungErkennen()) {
        throw std::logic_error("Auf Stellplatz " + std::to_string(stellplatz) + " steht noch ein Fahrzeug.");
    }

    parkplatz_verwaltung_.stellplatzVerlassen(stellplatz);
    if (parkplatz_verwaltung_.getStatus(stellplatz) == StellplatzStatus::Frei) {
        increaseAnzahl();
    }
    sensor.alarmBeenden();
    stellplatzLEDAktualisieren(stellplatz);
}

double ParkhausVerwaltung::ausfahrtTicketPruefen(const Ticket& ticket, Zeitpunkt zeitpunkt)
{
    parkhaus_.getAusfahrtSensor().statusUebermitteln();
    if (!parkhaus_.getAusfahrtSensor().fahrzeugErkennen()) {
        throw std::runtime_error("Kein Fahrzeug an der Ausfahrt.");
    }
    QRScanner& scanner = parkhaus_.getQRScanner();
    if (!scanner.QRCodeScan(ticket)) {
        throw std::runtime_error("QR-Code nicht lesbar.");
    }
    if (!scanner.bestaetigung()) {
        throw std::runtime_error("Ticket ungueltig oder bereits bezahlt.");
    }
    kennzeichenAnAusfahrtPruefen(ticket);

    ausfahrt_qr_code_ = ticket.getQrCode();
    ausfahrt_zeit_ = zeitpunkt;
    ausfahrt_betrag_ = Bezahlautomat::parkgebuehrBerechnen(ticket.getErstellungsZeit(), zeitpunkt);
    qInfo("Ticket %s: %d angefangene Stunde(n), %.2f EUR.", ausfahrt_qr_code_.c_str(),
          Bezahlautomat::angefangeneStunden(ticket.getErstellungsZeit(), zeitpunkt), ausfahrt_betrag_);
    return ausfahrt_betrag_;
}

void ParkhausVerwaltung::kennzeichenAnAusfahrtPruefen(const Ticket& ticket)
{
    const Kamera& kamera = parkhaus_.getAusfahrtKamera();
    if (!kamera.hatFahrzeug()) {
        return;
    }
    const std::string kennzeichen = kamera.kennzeichenErkennen();
    if (kennzeichen != ticket.getKennzeichen()) {
        throw std::runtime_error("Ticket gehoert zu " + ticket.getKennzeichen() + ", nicht zu "
                                 + kennzeichen + ".");
    }
}

ZahlungsErgebnis ParkhausVerwaltung::ausfahrtBezahlen(Zahlungsmethode methode, const Karte& karte)
{
    if (!hatOffeneAusfahrt()) {
        throw std::logic_error("Bitte zuerst das Ticket scannen.");
    }

    Zahlung zahlung(ausfahrt_betrag_, methode, karte);
    Bezahlautomat& automat = parkhaus_.getBezahlautomat();
    const ZahlungsErgebnis ergebnis = automat.kartenzahlungNFCVerarbeiten(zahlung, KalenderMonat::aus(ausfahrt_zeit_));
    qInfo("%s", automat.zahlungsbestaetigungSchicken(ergebnis).c_str());

    if (ergebnis != ZahlungsErgebnis::Erfolgreich) {
        berichtAnlegen("Zahlung abgelehnt", "Ticket " + ausfahrt_qr_code_ + ": "
                                                + Zahlung::ergebnisText(ergebnis) + ".",
                       ausfahrt_zeit_);
        return ergebnis;
    }

    ausfahrtAbrechnen();
    automat.ausfahrtFreigeben();
    return ergebnis;
}

void ParkhausVerwaltung::ausfahrtAbrechnen()
{
    const std::string kennzeichen = ticket_verwaltung_.ticketZuQrCode(ausfahrt_qr_code_).getKennzeichen();
    ticket_verwaltung_.ticketEntwerten(ausfahrt_qr_code_);

    if (parkplatz_verwaltung_.hatReservierung(kennzeichen)) {
        const int stellplatz = parkplatz_verwaltung_.reservierterStellplatz(kennzeichen);
        const bool war_reserviert = parkplatz_verwaltung_.getStatus(stellplatz) == StellplatzStatus::Reserviert;
        parkplatz_verwaltung_.stellplatzFreigeben(stellplatz);
        if (war_reserviert) {
            increaseAnzahl();
        }
        stellplatzLEDAktualisieren(stellplatz);
    }
    ausfahrt_qr_code_.clear();
    ausfahrt_betrag_ = 0.0;
}

bool ParkhausVerwaltung::ausfahrtAbschliessen()
{
    if (parkhaus_.getAusfahrtSensor().fahrzeugErkennen() || parkhaus_.getAusfahrtSchliessSensor().fahrzeugErkennen()) {
        qInfo("Schranke Ausfahrt bleibt offen: Fahrzeug im Schrankenbereich.");
        return false;
    }
    parkhaus_.getAusfahrtSchranke().schliessen();
    parkhaus_.getQRScanner().LEDLeuchtet(LEDFarbe::Aus);
    return true;
}

void ParkhausVerwaltung::stellplatzLEDAktualisieren(int stellplatz)
{
    LEDFarbe farbe = LEDFarbe::Aus;
    switch (parkplatz_verwaltung_.getStatus(stellplatz)) {
    case StellplatzStatus::Frei:
        farbe = LEDFarbe::Aus;
        break;
    case StellplatzStatus::Reserviert:
        farbe = LEDFarbe::Gruen;
        break;
    case StellplatzStatus::Belegt:
        farbe = LEDFarbe::Rot;
        break;
    }
    parkhaus_.getPraesenzSensor(stellplatz).LEDLeuchtet(farbe);
}

void ParkhausVerwaltung::berichtAnlegen(const std::string& fehler_typ, const std::string& beschreibung,
                                        Zeitpunkt zeitpunkt)
{
    bericht_verwaltung_.BerichtErstellen(zeitText(zeitpunkt), fehler_typ, beschreibung);
}
