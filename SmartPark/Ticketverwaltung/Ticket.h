#ifndef TICKET_H
#define TICKET_H

#include <string>
#include <chrono>

class TicketVerwaltung;
class TicketAutomat;
class RoutenPlanung;

class Ticket {
private:
    std::string qrcode_;
    std::chrono::system_clock::time_point erstellungs_zeit_;
    std::string status_;
    std::string zugewiesener_stell_platz_;

    TicketVerwaltung* ticket_verwaltung_;
    TicketAutomat* ticket_automat_;
    RoutenPlanung* routen_planung_;

public:
    Ticket();
};

#endif // TICKET_H
