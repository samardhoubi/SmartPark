#ifndef TICKET_H
#define TICKET_H

#include <chrono>
#include <string>

enum class TicketStatus {
    Gueltig,
    Verwendet
};


    class Ticket {
    friend class TicketVerwaltung;

private:
    std::string qrcode_;
    std::chrono::system_clock::time_point erstellungs_zeit_;
    TicketStatus status_;
    std::string zugewiesener_stell_platz_;
    std::string route_;
public:
    // a ticket is always created for one assigned parking spot
    explicit Ticket(const std::string& zugewiesener_stellplatz = "");

    const std::string& getQrCode() const { return qrcode_; }
    std::chrono::system_clock::time_point getErstellungsZeit() const { return erstellungs_zeit_; }
    TicketStatus getStatus() const { return status_; }
    std::string getStatusText() const;
    const std::string& getZugewiesenerStellplatz() const { return zugewiesener_stell_platz_; }
    const std::string& getRoute() const { return route_; }
};

#endif // TICKET_H
