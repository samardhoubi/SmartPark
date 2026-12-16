#ifndef ZAHLUNG_H
#define ZAHLUNG_H

#include <chrono>
#include <string>

enum class Zahlungsmethode {
    Kreditkarte,
    Debitkarte,
    NFC,
    SmartphoneWallet
};

enum class ZahlungsStatus {
    Offen,
    Bestaetigt,
    Abgelehnt
};

enum class ZahlungsErgebnis {
    Erfolgreich,
    KarteUngueltig,
    DeckungNichtAusreichend
};

// Monat und Jahr, gegen die das Ablaufdatum einer Karte geprueft wird.
struct KalenderMonat {
    int jahr;
    int monat;

    static KalenderMonat aus(std::chrono::system_clock::time_point zeitpunkt);
};

// Daten, die das Kartenterminal von der Karte liest
struct Karte {
    std::string nummer;
    int ablauf_monat;
    int ablauf_jahr;
    double verfuegbarer_betrag;
};

class Zahlung {
private:
    double betrag_;
    Zahlungsmethode zahlungsmethode_;
    Karte karte_;
    ZahlungsStatus status_;

public:
    Zahlung(double betrag, Zahlungsmethode zahlungsmethode, const Karte& karte);

    double getBetrag() const { return betrag_; }
    Zahlungsmethode getZahlungsmethode() const { return zahlungsmethode_; }
    ZahlungsStatus getStatus() const { return status_; }

    ZahlungsErgebnis zahlungspruefung(KalenderMonat heute) const;
    void zahlungsbestaetigung();
    void zahlungAblehnen();

    bool karteGueltig(KalenderMonat heute) const;
    static bool kartennummerGueltig(const std::string& nummer);
    static std::string ergebnisText(ZahlungsErgebnis ergebnis);
    static std::string methodeText(Zahlungsmethode methode);
};

#endif // ZAHLUNG_H
