#ifndef SCHRANKE_H
#define SCHRANKE_H

#include <string>

enum class SchrankenTyp {
    Einfahrt,
    Ausfahrt
};

// letzte Drehrichtung des Schrankenmotors
enum class MotorRichtung {
    Keine,    // Motor wurde noch nie bewegt
    Auf,
    Zu
};

// Aktor: Schranke mit Motor. Es gibt eine Einfahrts- und eine Ausfahrtsschranke.
// oeffnen()/schliessen() bewegen den Motor direkt (z.B. Bezahlautomat nach erfolgreicher Zahlung).
// Ueber oeffnenAnfordern()/schliessenAnfordern() steuert der NaeherungSensor die Schranke;
// geoeffnet wird dann nur mit gueltiger Freigabe (ParkhausVerwaltung / ZahlungsVerwaltung).
class Schranke
{
private:
    bool offen = false;
    SchrankenTyp typ_;
    bool freigabe_;               // gueltige Freigabe liegt vor
    int winkel_;                  // Schrankenbaum: 0 Grad = zu, 90 Grad = offen
    MotorRichtung motor_richtung_;
    int anzahl_bewegungen_;       // Motorbewegungen (oeffnen + schliessen)

public:
    explicit Schranke(SchrankenTyp typ = SchrankenTyp::Einfahrt);

    void oeffnen();
    void schliessen();

    bool istOffen() const { return offen; }
    SchrankenTyp getTyp() const { return typ_; }
    std::string getTypText() const;

    // Freigabe
    void freigabeErteilen();
    void freigabeEntziehen();
    bool hatFreigabe() const { return freigabe_; }

    // Signale des NaeherungSensors
    bool oeffnenAnfordern();
    void schliessenAnfordern();

    // Werte fuer die GUI
    int getWinkel() const { return winkel_; }
    MotorRichtung getMotorRichtung() const { return motor_richtung_; }
    std::string getMotorText() const;
    int getAnzahlBewegungen() const { return anzahl_bewegungen_; }
};

#endif // SCHRANKE_H
