#ifndef TICKETVERWALTUNG_H
#define TICKETVERWALTUNG_H

#include <string>
#include <vector>

class Ticket;
class ParkhausVerwaltung;

class TicketVerwaltung {
private:
    std::string ziel_punkt_;
    std::vector<Ticket*> tickets_;
    ParkhausVerwaltung* parkhaus_verwaltung_;

public:
    TicketVerwaltung();

    void TicketErstellen();
    void TicketSpeichern();
    void TicketStatusPrufen();
};

#endif // TICKETVERWALTUNG_H