#ifndef TICKETVERWALTUNG_H
#define TICKETVERWALTUNG_H

#include "Ticket.h"

#include <memory>
#include <string>
#include <vector>

class ParkhausVerwaltung;


class TicketVerwaltung {
private:
    using TicketListe = std::vector<std::unique_ptr<Ticket>>;

    std::string ziel_punkt_;
    TicketListe tickets_;
    ParkhausVerwaltung& parkhaus_verwaltung_;
    int naechste_ticket_nummer_;

    TicketListe::const_iterator ticketSuchen(const std::string& qr_code) const;
    std::string qrCodeErzeugen();

public:
    explicit TicketVerwaltung(ParkhausVerwaltung& parkhaus);

    //  sets the spot assigned by ParkplatzVerwaltung
    void setZielPunkt(const std::string& ziel_punkt);

    const Ticket& TicketErstellen();
    bool TicketSpeichern(const std::string& datei_pfad = "tickets.txt") const;
    bool TicketStatusPrufen(const std::string& qr_code) const;

    //  marks a ticket as used
    bool ticketEntwerten(const std::string& qr_code);
};

#endif // TICKETVERWALTUNG_H
