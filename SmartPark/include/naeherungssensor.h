#ifndef NAEHERUNGSSENSOR_H
#define NAEHERUNGSSENSOR_H

#include "sensor.h"

class Schranke;

// Fahrzeugdetektion an Ein- oder Ausfahrt (Induktionsschleife).
// Sequenzdiagramm "Fahrzeug hereingelassen":
//   Fahrzeug erkannt        -> Signal "oeffnen" an die Schranke
//   Fahrzeug durchgefahren  -> Signal "schliessen" an die Schranke
class NaeherungSensor : public Sensor
{
private:
    Schranke* schranke_;   // angeschlossene Schranke (nicht Besitzer)

public:
    explicit NaeherungSensor(SensorTyp typ = SensorTyp::NaeherungEinfahrt);

    void setSchranke(Schranke* schranke) { schranke_ = schranke; }
    Schranke* getSchranke() const { return schranke_; }

    bool belegungErkennen() override;
    void statusUebermitteln() override;

    bool fahrzeugErkennen();
};

#endif // NAEHERUNGSSENSOR_H
