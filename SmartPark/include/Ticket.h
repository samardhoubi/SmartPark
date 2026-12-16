#ifndef TICKET_H
#define TICKET_H

#include <chrono>
#include <string>

enum class TicketStatus {
    Gueltig,
    Verwendet
};

// Daten eines Parkvorgangs; nur die TicketVerwaltung darf sie aendern.
class Ticket {
    friend class TicketVerwaltung;

private:
    std::string qrcode_;
    std::chrono::system_clock::time_point erstellungs_zeit_;
    TicketStatus status_;
    std::string zugewiesener_stell_platz_;
    std::string route_;
    std::string kennzeichen_;

public:
    explicit Ticket(const std::string& zugewiesener_stellplatz = "",
                    const std::string& kennzeichen = "",
                    std::chrono::system_clock::time_point erstellungs_zeit
                    = std::chrono::system_clock::now());

    const std::string& getQrCode() const { return qrcode_; }
    std::chrono::system_clock::time_point getErstellungsZeit() const { return erstellungs_zeit_; }
    TicketStatus getStatus() const { return status_; }
    std::string getStatusText() const;
    const std::string& getZugewiesenerStellplatz() const { return zugewiesener_stell_platz_; }
    const std::string& getRoute() const { return route_; }
    const std::string& getKennzeichen() const { return kennzeichen_; }
};

#endif // TICKET_H
