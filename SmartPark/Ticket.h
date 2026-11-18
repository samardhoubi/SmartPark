#ifndef TICKET_H
#define TICKET_H

#include <string>
#include <chrono>

// Forward declarations
class TicketVerwaltung;
class TicketAutomat;

class Ticket {
private:
    // Allow TicketVerwaltung and TicketAutomat
    // to access the private ticket attributes.
    friend class TicketVerwaltung;
    friend class TicketAutomat;

    std::string qrcode_;
    std::chrono::system_clock::time_point erstellungs_zeit_;
    std::string status_;
    std::string zugewiesener_stell_platz_;

public:
    Ticket();
};

#endif // TICKET_H
