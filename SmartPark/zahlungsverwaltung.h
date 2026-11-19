#ifndef ZAHLUNGSVERWALTUNG_H
#define ZAHLUNGSVERWALTUNG_H

#include <vector>

class Zahlung;
class Bezahlautomat;
class ParkhausVerwaltung;

class ZahlungsVerwaltung {
    friend class Bezahlautomat;

private:
    std::vector<Zahlung*> zahlungen_;
    Bezahlautomat* bezahlautomat_;
    ParkhausVerwaltung* parkhaus_verwaltung_;

public:
    ZahlungsVerwaltung();

    bool zahlungspruefungDurchfuehren(Zahlung* zahlung);
    void zahlungsfreigabeDurchfuehren();
};

#endif // ZAHLUNGSVERWALTUNG_H
