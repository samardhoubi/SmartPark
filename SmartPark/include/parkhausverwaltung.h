#ifndef PARKHAUSVERWALTUNG_H
#define PARKHAUSVERWALTUNG_H
#include <vector>
class BerichtVerwaltung;
class HUB;
class TicketAutomat;
class TicketVerwaltung;
class QRScanner;
class ParkhausVerwaltung
{
    friend class TicketAutomat;
    friend class TicketVerwaltung;
private:
    int anzahlFreiePlaetze;
    BerichtVerwaltung* berichtVerwaltung;
    HUB* hUB;
    std::vector<TicketAutomat*>ticketAutomat;
    TicketVerwaltung* ticketVerwaltung;
    std::vector<QRScanner*>qRScanner;
public:
    ParkhausVerwaltung();
    ~ParkhausVerwaltung();
    bool hasFreeSpot() const;
    void warnMeldungen() const;
    void increaseAnzahl();
    void decreaseAnzahl();
    void updateState() const;
};

#endif