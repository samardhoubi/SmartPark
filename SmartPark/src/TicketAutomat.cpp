#include "TicketAutomat.h"
#include "RoutenPlanung.h"
#include "Ticket.h"
#include "parkhausverwaltung.h"

#include <QDebug>

TicketAutomat::TicketAutomat(ParkhausVerwaltung& parkhaus, Schranke& einfahrt, Schranke& ausfahrt)
    : standort_("Einfahrt"),
    status_(true),
    parkhaus_verwaltung_(parkhaus),
    einfahrt_schranke_(einfahrt),
    ausfahrt_schranke_(ausfahrt),
    tickets_{}
{
    parkhaus_verwaltung_.ticketAutomat.push_back(this);
}

bool TicketAutomat::ticketAusgabe(const Ticket& ticket)
{
    if (!status_) {
        qWarning("Ticketautomat (%s) ist nicht verfuegbar.", standort_.c_str());
        return false;
    }

    qInfo("%s", ticketDrucken(ticket).c_str());
    tickets_.push_back(&ticket);
    qInfo("Bitte nehmen Sie Ihr Ticket.");
    return true;
}

std::string TicketAutomat::ticketDrucken(const Ticket& ticket) const
{
    const int ebene = RoutenPlanung::ebeneVonStellplatz(ticket.getZugewiesenerStellplatz());
    const std::string ebenen_text = ebene >= 0 ? " (Ebene " + std::to_string(ebene) + ")" : "";

    return "----- PARKTICKET -----\n"
           "QR-Code:    " + ticket.getQrCode() + "\n"
                                  "Stellplatz: " + ticket.getZugewiesenerStellplatz() + ebenen_text + "\n"
                                                                "Route:      " + ticket.getRoute() + "\n"
                                 "----------------------";
}
