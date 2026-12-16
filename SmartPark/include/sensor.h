#ifndef SENSOR_H
#define SENSOR_H

#include <string>

// Abstrakte Basisklasse aller Sensoren im Parkhaus (UML: Sensor).
class Sensor {
private:
    std::string typ_;
    bool status_;

public:
    explicit Sensor(const std::string& typ);
    virtual ~Sensor() = default;

    const std::string& getTyp() const { return typ_; }
    bool getStatus() const { return status_; }
    void setStatus(bool status) { status_ = status; }

    virtual bool belegungErkennen() const = 0;
    virtual std::string statusUebermitteln() const = 0;
};

#endif // SENSOR_H
