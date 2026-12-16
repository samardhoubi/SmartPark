#ifndef PARKHAUS_H
#define PARKHAUS_H

#include "QRScanner.h"
#include "TicketAutomat.h"
#include "bezahlautomat.h"
#include "kamera.h"
#include "naeherungssensor.h"
#include "parkhausverwaltung.h"
#include "praesenzsensor.h"
#include "schranke.h"

#include <deque>
#include <string>

// Das Parkhaus mit seiner gesamten Hardware und der Steuerungssoftware (ParkhausVerwaltung).
class Parkhaus {
private:
    std::string name_;
    int ebenen_anzahl_;
    std::string adresse_;

    ParkhausVerwaltung verwaltung_;

    Schranke einfahrt_schranke_;
    Schranke ausfahrt_schranke_;
    NaeherungSensor einfahrt_sensor_;
    NaeherungSensor ausfahrt_sensor_;
    NaeherungSensor einfahrt_schliess_sensor_;
    NaeherungSensor ausfahrt_schliess_sensor_;
    Kamera einfahrt_kamera_;
    Kamera ausfahrt_kamera_;
    std::deque<PraesenzSensor> praesenz_sensoren_;
    std::deque<Kamera> stellplatz_kameras_;
    TicketAutomat ticket_automat_;
    QRScanner qr_scanner_;
    Bezahlautomat bezahlautomat_;

public:
    Parkhaus(const std::string& name, const std::string& adresse);
    Parkhaus(const Parkhaus&) = delete;
    Parkhaus& operator=(const Parkhaus&) = delete;

    std::string zustandsuebersicht() const;

    const std::string& getName() const { return name_; }
    const std::string& getAdresse() const { return adresse_; }
    int getEbenenAnzahl() const { return ebenen_anzahl_; }
    int getAnzahlStellplaetze() const { return static_cast<int>(praesenz_sensoren_.size()); }

    ParkhausVerwaltung& getVerwaltung() { return verwaltung_; }
    const ParkhausVerwaltung& getVerwaltung() const { return verwaltung_; }

    Schranke& getEinfahrtSchranke() { return einfahrt_schranke_; }
    Schranke& getAusfahrtSchranke() { return ausfahrt_schranke_; }
    const Schranke& getEinfahrtSchranke() const { return einfahrt_schranke_; }
    const Schranke& getAusfahrtSchranke() const { return ausfahrt_schranke_; }
    NaeherungSensor& getEinfahrtSensor() { return einfahrt_sensor_; }
    NaeherungSensor& getAusfahrtSensor() { return ausfahrt_sensor_; }
    NaeherungSensor& getEinfahrtSchliessSensor() { return einfahrt_schliess_sensor_; }
    NaeherungSensor& getAusfahrtSchliessSensor() { return ausfahrt_schliess_sensor_; }
    Kamera& getEinfahrtKamera() { return einfahrt_kamera_; }
    Kamera& getAusfahrtKamera() { return ausfahrt_kamera_; }
    TicketAutomat& getTicketAutomat() { return ticket_automat_; }
    QRScanner& getQRScanner() { return qr_scanner_; }
    Bezahlautomat& getBezahlautomat() { return bezahlautomat_; }

    PraesenzSensor& getPraesenzSensor(int stellplatz);
    Kamera& getStellplatzKamera(int stellplatz);
};

#endif // PARKHAUS_H
