#ifndef BEZAHLAUTOMAT_H
#define BEZAHLAUTOMAT_H

#include "zahlung.h"

#include <chrono>
#include <string>

class Schranke;
class ZahlungsVerwaltung;

// Bezahlautomat an der Ausfahrt: berechnet die Gebuehr und nimmt die Kartenzahlung an.
class Bezahlautomat {
private:
    std::string standort_;
    bool status_;
    ZahlungsVerwaltung& zahlungs_verwaltung_;
    Schranke& schranke_;

public:
    static constexpr double PREIS_PRO_STUNDE = 2.00;
    static constexpr double TAGESHOECHSTSATZ = 20.00;

    Bezahlautomat(ZahlungsVerwaltung& zahlungs_verwaltung, Schranke& ausfahrt_schranke);

    bool getStatus() const { return status_; }
    void setStatus(bool status) { status_ = status; }

    static int angefangeneStunden(std::chrono::system_clock::time_point einfahrt,
                                  std::chrono::system_clock::time_point ausfahrt);
    static double parkgebuehrBerechnen(std::chrono::system_clock::time_point einfahrt,
                                       std::chrono::system_clock::time_point ausfahrt);

    ZahlungsErgebnis kartenzahlungNFCVerarbeiten(Zahlung& zahlung, KalenderMonat heute);
    std::string zahlungsbestaetigungSchicken(ZahlungsErgebnis ergebnis) const;
    void ausfahrtFreigeben();
};

#endif // BEZAHLAUTOMAT_H
