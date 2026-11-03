#include "Ticket.h"

Ticket::Ticket()
    : qrcode_(""),
    erstellungs_zeit_(std::chrono::system_clock::now()),
    status_(""),
    zugewiesener_stell_platz_(""),
    ticket_verwaltung_(nullptr),
    ticket_automat_(nullptr),
    routen_planung_(nullptr)
{
}
