#include "TicketAutomat.h"
#include "Ticket.h"
#include "parkhausVerwaltung.h"

#include <iostream>

TicketAutomat::TicketAutomat(ParkhausVerwaltung* parkhaus)
    : standort_(""),
    status_(true),
    parkhaus_verwaltung_(parkhaus),
    schranken_{nullptr, nullptr},
    tickets_{}
{
    // Register this ticket machine in ParkhausVerwaltung.
    if (parkhaus_verwaltung_ != nullptr) {
        parkhaus_verwaltung_->ticketAutomat.push_back(this);
    }
}

void TicketAutomat::ticketAusgabe()
{
    if (!status_) {
        std::cout << "Ticketautomat ist nicht verfuegbar."
                  << std::endl;
        return;
    }

    std::cout << "Ihr Parkticket wurde ausgegeben."
              << std::endl;
    std::cout << "Bitte nehmen Sie Ihr Ticket."
              << std::endl;
}

void TicketAutomat::ticketDrucken()
{
    if (!status_) {
        std::cout << "Ticketautomat ist nicht verfuegbar."
                  << std::endl;
        return;
    }

    if (tickets_.empty()) {
        std::cout << "Kein Ticket zum Drucken vorhanden."
                  << std::endl;
        return;
    }

    for (const Ticket* ticket : tickets_) {
        if (ticket == nullptr) {
            continue;
        }

        std::cout << "\n----- PARKTICKET -----" << std::endl;
        std::cout << "QR-Code: "
                  << ticket->qrcode_ << std::endl;
        std::cout << "Stellplatz: "
                  << ticket->zugewiesener_stell_platz_
                  << std::endl;
        std::cout << "----------------------" << std::endl;
    }
}
