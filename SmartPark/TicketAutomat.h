#ifndef TICKETAUTOMAT_H
#define TICKETAUTOMAT_H

#include <array>
#include <string>
#include <vector>

class ParkhausVerwaltung;
class Schranke;
class Ticket;
class TicketVerwaltung;

class TicketAutomat {
    friend class TicketVerwaltung;

private:
    std::string standort_;
    bool status_;

    ParkhausVerwaltung* parkhaus_verwaltung_;
    std::array<Schranke*, 2> schranken_;
    std::vector<Ticket*> tickets_;

public:
    TicketAutomat(ParkhausVerwaltung* parkhaus);

    void ticketAusgabe();
    void ticketDrucken();
};

#endif // TICKETAUTOMAT_H
