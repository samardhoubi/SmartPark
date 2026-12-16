#ifndef ZAHLUNGSVERWALTUNG_H
#define ZAHLUNGSVERWALTUNG_H

#include "zahlung.h"

#include <vector>

// Prueft Zahlungen und fuehrt Buch ueber alle Zahlungsversuche.
class ZahlungsVerwaltung {
private:
    std::vector<Zahlung> zahlungen_;

public:
    ZahlungsVerwaltung();

    ZahlungsErgebnis zahlungspruefungDurchfuehren(Zahlung& zahlung, KalenderMonat heute);
    void zahlungsfreigabeDurchfuehren(Zahlung& zahlung);

    const std::vector<Zahlung>& getZahlungen() const { return zahlungen_; }
    double getUmsatz() const;
    int getAnzahlAbgelehnt() const;
};

#endif // ZAHLUNGSVERWALTUNG_H
