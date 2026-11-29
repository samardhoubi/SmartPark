#include "Ticket.h"

Ticket::Ticket(const std::string& zugewiesener_stellplatz)
    : qrcode_(""),
    erstellungs_zeit_(std::chrono::system_clock::now()),
    status_(TicketStatus::Gueltig),
    zugewiesener_stell_platz_(zugewiesener_stellplatz),
    route_("")
{
}

std::string Ticket::getStatusText() const
{
    switch (status_) {
    case TicketStatus::Gueltig:
        return "gueltig";
    case TicketStatus::Verwendet:
        return "verwendet";
    }
    return "unbekannt";
}
