#include "zahlung.h"

#include <cctype>
#include <ctime>

namespace {
const std::size_t MIN_KARTENNUMMER_LAENGE = 13;
const std::size_t MAX_KARTENNUMMER_LAENGE = 19;
const int MONATE_PRO_JAHR = 12;
const int JAHR_BASIS = 1900;

std::string nurZiffern(const std::string& text)
{
    std::string ziffern;
    for (char zeichen : text) {
        if (zeichen != ' ') {
            ziffern += zeichen;
        }
    }
    return ziffern;
}

bool luhnPruefung(const std::string& ziffern)
{
    int summe = 0;
    bool verdoppeln = false;
    for (auto stelle = ziffern.rbegin(); stelle != ziffern.rend(); ++stelle) {
        int wert = *stelle - '0';
        if (verdoppeln) {
            wert *= 2;
            if (wert > 9) {
                wert -= 9;
            }
        }
        summe += wert;
        verdoppeln = !verdoppeln;
    }
    return summe % 10 == 0;
}
}

KalenderMonat KalenderMonat::aus(std::chrono::system_clock::time_point zeitpunkt)
{
    const std::time_t zeit = std::chrono::system_clock::to_time_t(zeitpunkt);
    const std::tm* datum = std::localtime(&zeit);
    return {datum->tm_year + JAHR_BASIS, datum->tm_mon + 1};
}

Zahlung::Zahlung(double betrag, Zahlungsmethode zahlungsmethode, const Karte& karte)
    : betrag_(betrag),
      zahlungsmethode_(zahlungsmethode),
      karte_(karte),
      status_(ZahlungsStatus::Offen)
{
}

ZahlungsErgebnis Zahlung::zahlungspruefung(KalenderMonat heute) const
{
    if (!karteGueltig(heute)) {
        return ZahlungsErgebnis::KarteUngueltig;
    }
    if (karte_.verfuegbarer_betrag < betrag_) {
        return ZahlungsErgebnis::DeckungNichtAusreichend;
    }
    return ZahlungsErgebnis::Erfolgreich;
}

bool Zahlung::karteGueltig(KalenderMonat heute) const
{
    if (!kartennummerGueltig(karte_.nummer)) {
        return false;
    }
    if (karte_.ablauf_monat < 1 || karte_.ablauf_monat > MONATE_PRO_JAHR) {
        return false;
    }
    const bool abgelaufen = karte_.ablauf_jahr < heute.jahr
                            || (karte_.ablauf_jahr == heute.jahr && karte_.ablauf_monat < heute.monat);
    return !abgelaufen;
}

void Zahlung::zahlungsbestaetigung()
{
    status_ = ZahlungsStatus::Bestaetigt;
}

void Zahlung::zahlungAblehnen()
{
    status_ = ZahlungsStatus::Abgelehnt;
}

bool Zahlung::kartennummerGueltig(const std::string& nummer)
{
    const std::string ziffern = nurZiffern(nummer);
    if (ziffern.size() < MIN_KARTENNUMMER_LAENGE || ziffern.size() > MAX_KARTENNUMMER_LAENGE) {
        return false;
    }
    for (char zeichen : ziffern) {
        if (!std::isdigit(static_cast<unsigned char>(zeichen))) {
            return false;
        }
    }
    return luhnPruefung(ziffern);
}

std::string Zahlung::ergebnisText(ZahlungsErgebnis ergebnis)
{
    switch (ergebnis) {
    case ZahlungsErgebnis::Erfolgreich:
        return "Zahlung erfolgreich";
    case ZahlungsErgebnis::KarteUngueltig:
        return "Karte ungueltig";
    case ZahlungsErgebnis::DeckungNichtAusreichend:
        return "Deckung nicht ausreichend";
    }
    return "unbekannter Fehler";
}

std::string Zahlung::methodeText(Zahlungsmethode methode)
{
    switch (methode) {
    case Zahlungsmethode::Kreditkarte:
        return "Kreditkarte";
    case Zahlungsmethode::Debitkarte:
        return "Debitkarte";
    case Zahlungsmethode::NFC:
        return "NFC";
    case Zahlungsmethode::SmartphoneWallet:
        return "Smartphone Wallet";
    }
    return "unbekannt";
}
