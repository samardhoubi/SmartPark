#include "QRScanner.h"
#include "Ticket.h"

#include <QDebug>

QRScanner::QRScanner(ParkhausVerwaltung& parkhaus, PraesenzSensor& praesenz_sensor)
    : status_(true),
    parkhaus_verwaltung_(parkhaus),
    praesenz_sensor_(praesenz_sensor),
    led_farbe_(LEDFarbe::Gruen),
    belegter_stellplatz_(""),
    ticket_stellplatz_("")
{
}


void QRScanner::belegungEmpfangen(const std::string& stellplatz)
{
    belegter_stellplatz_ = stellplatz;
    LEDLeuchtet(LEDFarbe::Gelb);
}


bool QRScanner::QRCodeScan(const Ticket& ticket)
{
    if (!status_) {
        qWarning("QR-Scanner ist nicht verfuegbar.");
        return false;
    }

    if (ticket.getQrCode().empty() || ticket.getStatus() != TicketStatus::Gueltig) {
        qWarning("QR-Code ungueltig oder Ticket bereits verwendet.");
        LEDLeuchtet(LEDFarbe::Rot);
        return false;
    }

    ticket_stellplatz_ = ticket.getZugewiesenerStellplatz();
    qInfo("QR-Code %s gelesen.", ticket.getQrCode().c_str());
    return true;
}


bool QRScanner::bestaetigung()
{
    if (!status_) {
        qWarning("QR-Scanner ist nicht verfuegbar.");
        return false;
    }

    if (belegter_stellplatz_.empty() || ticket_stellplatz_.empty()) {
        qWarning("Bestaetigung nicht moeglich: Belegung oder Ticket fehlt.");
        return false;
    }

    if (belegter_stellplatz_ != ticket_stellplatz_) {
        qWarning("Falscher Stellplatz: belegt %s, zugewiesen %s.",
                 belegter_stellplatz_.c_str(), ticket_stellplatz_.c_str());
        LEDLeuchtet(LEDFarbe::Rot);
        return false;
    }

    qInfo("Stellplatz %s bestaetigt.", ticket_stellplatz_.c_str());
    LEDLeuchtet(LEDFarbe::Gruen);
    return true;
}

void QRScanner::LEDLeuchtet(LEDFarbe farbe)
{
    led_farbe_ = farbe;

    switch (farbe) {
    case LEDFarbe::Gruen:
        qInfo("LED: Gruen");
        break;
    case LEDFarbe::Rot:
        qInfo("LED: Rot");
        break;
    case LEDFarbe::Gelb:
        qInfo("LED: Gelb");
        break;
    }
}
