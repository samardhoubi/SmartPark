#ifndef TICKETVERWALTUNG_H
#define TICKETVERWALTUNG_H

#include "Ticket.h"

#include <chrono>
#include <functional>
#include <memory>
#include <string>
#include <vector>

// Erstellt, speichert und prueft alle Parktickets.
class TicketVerwaltung {
private:
    using TicketListe = std::vector<std::unique_ptr<Ticket>>;

    std::string ziel_punkt_;
    TicketListe tickets_;
    int naechste_ticket_nummer_;

    TicketListe::const_iterator ticketSuchen(const std::string& qr_code) const;
    TicketListe::const_iterator gueltigesTicketSuchen(const std::string& kennzeichen) const;
    std::string qrCodeErzeugen();

public:
    TicketVerwaltung();

    void setZielPunkt(const std::string& ziel_punkt);

    const Ticket& TicketErstellen(const std::string& kennzeichen,
                                  std::chrono::system_clock::time_point einfahrt_zeit
                                  = std::chrono::system_clock::now());
    bool TicketSpeichern(const std::string& datei_pfad = "tickets.txt") const;
    bool TicketStatusPrufen(const std::string& qr_code) const;
    bool ticketEntwerten(const std::string& qr_code);

    bool hatGueltigesTicket(const std::string& kennzeichen) const;
    const Ticket& ticketZuQrCode(const std::string& qr_code) const;
    const Ticket& gueltigesTicketZuKennzeichen(const std::string& kennzeichen) const;
    std::vector<std::reference_wrapper<const Ticket>> getGueltigeTickets() const;
};

#endif // TICKETVERWALTUNG_H
