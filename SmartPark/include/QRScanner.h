#ifndef QRSCANNER_H
#define QRSCANNER_H

#include <string>

class ParkhausVerwaltung;
class PraesenzSensor;
class Ticket;

enum class LEDFarbe {
    Gruen,
    Rot,
    Gelb
};

class QRScanner {
private:
    bool status_;
    [[maybe_unused]] ParkhausVerwaltung& parkhaus_verwaltung_;
    [[maybe_unused]] PraesenzSensor& praesenz_sensor_;

    LEDFarbe led_farbe_;               // current LED colour (for tests and GUI)
    std::string belegter_stellplatz_;  //  spot reported by the PraesenzSensor
    std::string ticket_stellplatz_;    // spot read from the QR code

public:
    QRScanner(ParkhausVerwaltung& parkhaus, PraesenzSensor& praesenz_sensor);

    bool getStatus() const { return status_; }
    void setStatus(bool status) { status_ = status; }
    LEDFarbe getLEDFarbe() const { return led_farbe_; }

    // receives the occupied spot from the PraesenzSensor (sequence diagram "Fahrzeug parkt");
    void belegungEmpfangen(const std::string& stellplatz);

    bool QRCodeScan(const Ticket& ticket);
    bool bestaetigung();
    void LEDLeuchtet(LEDFarbe farbe);
};

#endif // QRSCANNER_H
