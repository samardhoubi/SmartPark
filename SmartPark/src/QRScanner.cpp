#include "QRScanner.h"
#include "Ticket.h"
#include "TicketVerwaltung.h"

#include <QDebug>

QRScanner::QRScanner(TicketVerwaltung& ticket_verwaltung)
    : status_(true),
      ticket_verwaltung_(ticket_verwaltung),
      led_farbe_(LEDFarbe::Aus),
      gelesener_qr_code_("")
{
}

bool QRScanner::QRCodeScan(const Ticket& ticket)
{
    gelesener_qr_code_.clear();
    if (!status_) {
        qWarning("QR-Scanner ist nicht verfuegbar.");
        return false;
    }
    if (ticket.getQrCode().empty()) {
        qWarning("QR-Code nicht lesbar.");
        LEDLeuchtet(LEDFarbe::Rot);
        return false;
    }

    gelesener_qr_code_ = ticket.getQrCode();
    LEDLeuchtet(LEDFarbe::Gelb);
    qInfo("QR-Code %s gelesen.", gelesener_qr_code_.c_str());
    return true;
}

bool QRScanner::bestaetigung()
{
    if (!status_) {
        qWarning("QR-Scanner ist nicht verfuegbar.");
        return false;
    }
    if (gelesener_qr_code_.empty()) {
        qWarning("Bestaetigung nicht moeglich: kein QR-Code gelesen.");
        return false;
    }

    const bool gueltig = ticket_verwaltung_.TicketStatusPrufen(gelesener_qr_code_);
    LEDLeuchtet(gueltig ? LEDFarbe::Gruen : LEDFarbe::Rot);
    return gueltig;
}

void QRScanner::LEDLeuchtet(LEDFarbe farbe)
{
    led_farbe_ = farbe;
}
