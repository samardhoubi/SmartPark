#ifndef NAEHERUNGSSENSOR_H
#define NAEHERUNGSSENSOR_H

#include "sensor.h"

#include <string>

// Induktionsschleife vor einer Schranke: erkennt, ob ein Fahrzeug davor steht.
class NaeherungSensor : public Sensor {
private:
    std::string standort_;
    bool fahrzeug_erkannt_;

public:
    explicit NaeherungSensor(const std::string& standort);

    const std::string& getStandort() const { return standort_; }

    void setFahrzeugErkannt(bool erkannt) { fahrzeug_erkannt_ = erkannt; }

    bool fahrzeugErkennen() const;
    bool belegungErkennen() const override;
    std::string statusUebermitteln() const override;
};

#endif // NAEHERUNGSSENSOR_H
