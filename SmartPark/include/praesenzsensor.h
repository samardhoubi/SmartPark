#ifndef PRAESENZSENSOR_H
#define PRAESENZSENSOR_H

#include "ledfarbe.h"
#include "sensor.h"

#include <string>

// Radarsensor ueber einem Stellplatz mit LED-Anzeige.
class PraesenzSensor : public Sensor {
private:
    int id_;
    bool is_present_;
    int ebene_;
    std::string bereich_;
    LEDFarbe led_farbe_;
    bool alarm_aktiv_;

public:
    PraesenzSensor(int id, int ebene, const std::string& bereich);

    int getId() const { return id_; }
    int getEbene() const { return ebene_; }
    const std::string& getBereich() const { return bereich_; }

    void setIsPresent(bool is_present) { is_present_ = is_present; }

    bool belegungErkennen() const override;
    std::string statusUebermitteln() const override;
    bool SignalUndInfosSenden() const;

    void LEDLeuchtet(LEDFarbe farbe);
    LEDFarbe getLEDFarbe() const { return led_farbe_; }
    bool LEDBlinkt() const { return alarm_aktiv_; }

    void alarmAusloesen();
    void alarmBeenden();
    bool istAlarmAktiv() const { return alarm_aktiv_; }
};

#endif // PRAESENZSENSOR_H
