#ifndef PRAESENZSENSOR_H
#define PRAESENZSENSOR_H

#include "sensor.h"

#include <functional>

// Ueberwacht genau einen Stellplatz (Sequenzdiagramm "Fahrzeug parkt").
// Der Empfaenger (z.B. der QRScanner) wird ueber eine Funktion angebunden,
// so bleibt der Sensor unabhaengig von den anderen Klassen.
class PraesenzSensor : public Sensor
{
private:
    int stellplatz_;   // 0 = keinem Stellplatz zugeordnet
    std::function<void(int stellplatz, bool belegt)> empfaenger_;

public:
    explicit PraesenzSensor(int stellplatz = 0);

    int getStellplatz() const { return stellplatz_; }
    void setStellplatz(int stellplatz) { stellplatz_ = stellplatz; }

    void setEmpfaenger(std::function<void(int stellplatz, bool belegt)> empfaenger)
    {
        empfaenger_ = std::move(empfaenger);
    }

    bool belegungErkennen() override;
    void statusUebermitteln() override;
};

#endif // PRAESENZSENSOR_H
