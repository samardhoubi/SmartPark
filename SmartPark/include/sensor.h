#ifndef SENSOR_H
#define SENSOR_H

#include <string>

// Art des Sensors (Attribut "Typ" aus dem Klassendiagramm)
enum class SensorTyp {
    Praesenz,            // Stellplatz (radarbasiert)
    NaeherungEinfahrt,   // Fahrzeugdetektion an der Einfahrt
    NaeherungAusfahrt    // Fahrzeugdetektion an der Ausfahrt
};

// Abstrakte Basisklasse aller Sensoren.
// Die Sensoren werden simuliert: setFahrzeugVorhanden() ersetzt die echte Messung
// (Eingang fuer GUI und Tests), die Fachlogik arbeitet danach wie bei echter Hardware.
class Sensor
{
protected:
    bool status_;               // Betriebszustand: true = betriebsbereit, false = Ausfall
    SensorTyp typ_;
    bool fahrzeug_vorhanden_;   // simulierte Messgroesse
    int anzahl_meldungen_;      // wie oft statusUebermitteln() erfolgreich gesendet hat

    explicit Sensor(SensorTyp typ);

public:
    virtual ~Sensor() = default;

    bool getStatus() const { return status_; }
    void setStatus(bool status) { status_ = status; }

    SensorTyp getTyp() const { return typ_; }
    std::string getTypText() const;

    // Simulation der Messgroesse (GUI-Button / Testfall)
    void setFahrzeugVorhanden(bool vorhanden) { fahrzeug_vorhanden_ = vorhanden; }
    bool getFahrzeugVorhanden() const { return fahrzeug_vorhanden_; }
    int getAnzahlMeldungen() const { return anzahl_meldungen_; }

    // erfasst den aktuellen Zustand des ueberwachten Bereichs
    virtual bool belegungErkennen() = 0;
    // sendet die erkannten Informationen an die zustaendige Verwaltungskomponente
    virtual void statusUebermitteln() = 0;
};

#endif // SENSOR_H
