
#include "TicketVerwaltung.h"
#include "Ticket.h"
#include "parkhausVerwaltung.h"
#include "TicketAutomat.h"

#include <chrono>
#include <fstream>
#include <iostream>

namespace {
const char* const TICKET_DATEI = "tickets.txt";
}

TicketVerwaltung::TicketVerwaltung(ParkhausVerwaltung* parkhaus)
    : ziel_punkt_(""),
    tickets_{},
    parkhaus_verwaltung_(parkhaus)
{
    // Register this TicketVerwaltung in ParkhausVerwaltung.
    if (parkhaus_verwaltung_ != nullptr) {
        parkhaus_verwaltung_->ticketVerwaltung = this;
    }
}

void TicketVerwaltung::TicketErstellen()
{
    Ticket* ticket = new Ticket();

    // Generate a QR code.
    ticket->qrcode_ = "QR-" + std::to_string(
                          std::chrono::system_clock::now()
                              .time_since_epoch().count()
                          );

    // Set the ticket status.
    ticket->status_ = "gueltig";

    // TODO: Get the assigned parking space from ParkplatzVerwaltung.
    ticket->zugewiesener_stell_platz_ = ziel_punkt_;

    // Store the ticket in TicketVerwaltung.
    tickets_.push_back(ticket);

    // Share the same ticket pointer with connected ticket machines.
    if (parkhaus_verwaltung_ != nullptr) {
        for (TicketAutomat* automat :
             parkhaus_verwaltung_->ticketAutomat) {

            if (automat != nullptr) {
                automat->tickets_.push_back(ticket);
            }
        }
    }
}

void TicketVerwaltung::TicketSpeichern()
{
    std::ofstream datei(TICKET_DATEI);

    if (!datei.is_open()) {
        std::cout << "Fehler beim Speichern der Tickets."
                  << std::endl;
        return;
    }

    for (const Ticket* ticket : tickets_) {
        if (ticket == nullptr) {
            continue;
        }

        datei << ticket->qrcode_ << ";"
              << ticket->status_ << ";"
              << ticket->zugewiesener_stell_platz_
              << "\n";
    }

    datei.close();

    std::cout << "Tickets wurden gespeichert."
              << std::endl;
}

void TicketVerwaltung::TicketStatusPrufen()
{
    for (const Ticket* ticket : tickets_) {
        if (ticket == nullptr) {
            continue;
        }

        if (ticket->status_ == "gueltig") {
            std::cout << "Ticket ist gueltig."
                      << std::endl;
        }
        else {
            std::cout << "Ticket wurde bereits verwendet."
                      << std::endl;
        }
    }
}
