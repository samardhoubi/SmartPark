#ifndef TICKETAUTOMAT_H
#define TICKETAUTOMAT_H

#include <string>
#include <vector>

class ParkhausVerwaltung;
class Schranke;
class Ticket;

class TicketAutomat {
private:
    std::string standort_;
    bool status_;

    ParkhausVerwaltung& parkhaus_verwaltung_;
    [[maybe_unused]] Schranke& einfahrt_schranke_;
    [[maybe_unused]] Schranke& ausfahrt_schranke_;
    std::vector<const Ticket*> tickets_;

public:
    TicketAutomat(ParkhausVerwaltung& parkhaus, Schranke& einfahrt, Schranke& ausfahrt);

    bool getStatus() const { return status_; }
    void setStatus(bool status) { status_ = status; }

    bool ticketAusgabe(const Ticket& ticket);
    std::string ticketDrucken(const Ticket& ticket) const;
};

#endif // TICKETAUTOMAT_H
