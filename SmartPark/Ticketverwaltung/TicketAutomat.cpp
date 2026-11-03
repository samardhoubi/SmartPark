#include "TicketAutomat.h"

TicketAutomat::TicketAutomat()
    : standort_(""),
    status_(true),
    parkhaus_verwaltung_(nullptr),
    schranken_{nullptr, nullptr},
    tickets_{}
{
}

void TicketAutomat::ticketAusgabe() {
}

void TicketAutomat::ticketDrucken() {
}
