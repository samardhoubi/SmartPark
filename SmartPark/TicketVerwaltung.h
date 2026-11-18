
#ifndef TICKETVERWALTUNG_H
#define TICKETVERWALTUNG_H

#include <string>
#include <vector>

class Ticket;
class ParkhausVerwaltung;
class TicketAutomat;

class TicketVerwaltung {
    friend class TicketAutomat;

private:
    std::string ziel_punkt_;
    std::vector<Ticket*> tickets_;
    ParkhausVerwaltung* parkhaus_verwaltung_;

public:
    TicketVerwaltung(ParkhausVerwaltung* parkhaus);

    void TicketErstellen();
    void TicketSpeichern();
    void TicketStatusPrufen();
};

#endif // TICKETVERWALTUNG_H
