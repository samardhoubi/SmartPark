#ifndef QRSCANNER_H
#define QRSCANNER_H

#include "ledfarbe.h"

#include <string>

class Ticket;
class TicketVerwaltung;

// QR-Scanner am Bezahlautomaten der Ausfahrt: liest das Ticket und prueft es.
class QRScanner {
private:
    bool status_;
    TicketVerwaltung& ticket_verwaltung_;
    LEDFarbe led_farbe_;
    std::string gelesener_qr_code_;

public:
    explicit QRScanner(TicketVerwaltung& ticket_verwaltung);

    bool getStatus() const { return status_; }
    void setStatus(bool status) { status_ = status; }
    LEDFarbe getLEDFarbe() const { return led_farbe_; }
    const std::string& getGelesenerQrCode() const { return gelesener_qr_code_; }

    bool QRCodeScan(const Ticket& ticket);
    bool bestaetigung();
    void LEDLeuchtet(LEDFarbe farbe);
};

#endif // QRSCANNER_H
