#include "Ticket.h"

Ticket::Ticket(const std::string& zugewiesener_stellplatz,
               const std::string& kennzeichen,
               std::chrono::system_clock::time_point erstellungs_zeit)
    : qrcode_(""),
      erstellungs_zeit_(erstellungs_zeit),
      status_(TicketStatus::Gueltig),
      zugewiesener_stell_platz_(zugewiesener_stellplatz),
      route_(""),
      kennzeichen_(kennzeichen)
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
