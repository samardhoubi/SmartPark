#ifndef ZAHLUNG_H
#define ZAHLUNG_H

#include <string>

class ZahlungsVerwaltung;

class Zahlung {
private:
    double betrag_;
    std::string zahlungsmethode_;
    std::string status_;

    ZahlungsVerwaltung* zahlungs_verwaltung_;

public:
    Zahlung(double betrag, const std::string& zahlungsmethode);

    bool zahlungspruefung();
    void zahlungsbestaetigung();
};

#endif // ZAHLUNG_H
