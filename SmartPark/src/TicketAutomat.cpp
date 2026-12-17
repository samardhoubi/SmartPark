#include "TicketAutomat.h"
#include "RoutenPlanung.h"
#include "Ticket.h"
#include "schranke.h"
#include "zeitformat.h"

#include <QDebug>

TicketAutomat::TicketAutomat(Schranke& einfahrt_schranke)
    : standort_("Einfahrt"),
    status_(true),
    einfahrt_schranke_(einfahrt_schranke),
    ausgegebene_qr_codes_{}
{
}

bool TicketAutomat::ticketAusgabe(const Ticket& ticket)
{
    if (!status_) {
        qWarning("Ticketautomat (%s) ist nicht verfuegbar.", standort_.c_str());
        return false;
    }

    qInfo("%s", ticketDrucken(ticket).c_str());
    ausgegebene_qr_codes_.push_back(ticket.getQrCode());
    qInfo("Bitte nehmen Sie Ihr Ticket.");
    einfahrt_schranke_.oeffnen();
    return true;
}

std::string TicketAutomat::ticketDrucken(const Ticket& ticket) const
{
    const int ebene = RoutenPlanung::ebeneVonStellplatz(ticket.getZugewiesenerStellplatz());
    const std::string ebenen_text = ebene >= 0 ? " (Ebene " + std::to_string(ebene) + ")" : "";

    return "----- PARKTICKET -----\n"
           "QR-Code:    " + ticket.getQrCode() + "\n"
                                  "Kennzeichen: " + ticket.getKennzeichen() + "\n"
                                       "Einfahrt:   " + zeitText(ticket.getErstellungsZeit()) + "\n"
                                                     "Stellplatz: " + ticket.getZugewiesenerStellplatz() + ebenen_text + "\n"
                                                                "Route:      " + ticket.getRoute() + "\n"
                                 "----------------------";
}
