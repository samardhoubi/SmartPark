#ifndef BEZAHLAUTOMAT_H
#define BEZAHLAUTOMAT_H

#include <string>

class ZahlungsVerwaltung;
class Schranke;
class Zahlung;

class Bezahlautomat {
private:
    std::string standort_;
    bool status_;

    ZahlungsVerwaltung* zahlungs_verwaltung_;
    Schranke* schranke_;

public:
    Bezahlautomat(ZahlungsVerwaltung* zahlungs_verwaltung, Schranke* schranke);

    void kartenzahlungNFCVerarbeiten();
    bool zahlungsbestaetigungSchicken(Zahlung* zahlung);
    void ausfahrtFreigeben();
};

#endif // BEZAHLAUTOMAT_H
