#ifndef TICKET_H
#define TICKET_H

#include <string>
#include <chrono>

class TicketVerwaltung;
class TicketAutomat;

class Ticket {
private:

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
