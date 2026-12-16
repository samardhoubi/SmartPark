#ifndef TICKETAUTOMAT_H
#define TICKETAUTOMAT_H

#include <string>
#include <vector>

class Schranke;
class Ticket;

// Ticketautomat an der Einfahrt: druckt das Ticket und oeffnet die Schranke.
class TicketAutomat {
private:
    std::string standort_;
    bool status_;
    Schranke& einfahrt_schranke_;
    std::vector<std::string> ausgegebene_qr_codes_;

public:
    explicit TicketAutomat(Schranke& einfahrt_schranke);

    bool getStatus() const { return status_; }
    void setStatus(bool status) { status_ = status; }
    std::size_t getAnzahlAusgegeben() const { return ausgegebene_qr_codes_.size(); }

    bool ticketAusgabe(const Ticket& ticket);
    std::string ticketDrucken(const Ticket& ticket) const;
};

#endif // TICKETAUTOMAT_H
