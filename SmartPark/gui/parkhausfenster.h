#ifndef PARKHAUSFENSTER_H
#define PARKHAUSFENSTER_H

#include "QRScanner.h"
#include "TicketAutomat.h"
#include "TicketVerwaltung.h"
#include "parkhausverwaltung.h"
#include "parkplatzverwaltung.h"
#include "praesenzsensor.h"
#include "naeherungssensor.h"
#include "schranke.h"
#include "berichtverwaltung.h"
#include "zahlung.h"
#include "zahlungsverwaltung.h"
#include "bezahlautomat.h"

#include <QMainWindow>

#include <deque>
#include <map>
#include <memory>
#include <string>
#include <vector>
#include <QString>

class GrundrissWidget;
class QComboBox;
class QLabel;
class QPlainTextEdit;
class QPushButton;
class QSpinBox;

// Hauptfenster: Einfahrt, Parken, Sensoren,
// Schranken und Ausfahrt.
class ParkhausFenster : public QMainWindow
{
    Q_OBJECT

public:
    ParkhausFenster();
    ~ParkhausFenster() override;

private slots:
    void ticketZiehen();
    void fahrzeugParkt();
    void qrCodeScannen();
    void ticketAuswaehlen(int index);
    void ebeneAnzeigen(int ebene);
    void berichtErstellen();
    void berichtSpeichern();
    void berichtAnzeigen();
    void bezahlen();

private:

    // Fachklassen
    ParkhausVerwaltung parkhaus_verwaltung_;
    ParkplatzVerwaltung parkplatz_verwaltung_;
    BerichtVerwaltung bericht_verwaltung_;

    // Schranken
    Schranke einfahrt_schranke_;
    Schranke ausfahrt_schranke_;

    // Naeherungssensoren
    NaeherungSensor einfahrt_sensor_;
    NaeherungSensor ausfahrt_sensor_;

    ZahlungsVerwaltung zahlungs_verwaltung_;
    Bezahlautomat bezahlautomat_;

    std::deque<Zahlung> zahlungen_;

    TicketVerwaltung ticket_verwaltung_;
    TicketAutomat ticket_automat_;

    // Ein Praesenzsensor pro Stellplatz
    std::deque<PraesenzSensor> sensoren_;

    // Ein QR-Scanner pro Stellplatz
    std::vector<std::unique_ptr<QRScanner>> qr_scanner_;

    // Ausgegebene Tickets
    std::vector<const Ticket*> tickets_;

    // QR-Code -> Stellplatz
    std::map<std::string, int> fahrzeug_position_;

    // Einfahrt
    QPushButton* ticket_button_;
    QLabel* frei_anzeige_;
    QLabel* ticket_anzeige_;

    // Grundriss
    GrundrissWidget* grundriss_;
    std::vector<QPushButton*> ebenen_buttons_;

    // Stellplatz und QR-Scanner
    QComboBox* ticket_auswahl_;
    QSpinBox* stellplatz_auswahl_;
    QPushButton* parken_button_;
    QPushButton* scannen_button_;

    // Berichtverwaltung
    QPushButton* bericht_erstellen_button_;
    QPushButton* bericht_speichern_button_;
    QPushButton* bericht_anzeigen_button_;
    QPlainTextEdit* bericht_ausgabe_;

    // LED und Protokoll
    QLabel* led_anzeige_;
    QLabel* scanner_meldung_;
    QPlainTextEdit* protokoll_;

    // Ausfahrt
    QComboBox* ausfahrt_ticket_auswahl_;
    QComboBox* zahlungsmethode_auswahl_;
    QPushButton* bezahlen_button_;
    QLabel* ausfahrt_schranke_anzeige_;
    QLabel* ausfahrt_meldung_;

    // -------------------------------------
    // Sensoren und Aktoren - Einfahrt
    // -------------------------------------

    QLabel* einfahrt_sensor_anzeige_ = nullptr;
    QLabel* einfahrt_motor_anzeige_ = nullptr;
    QLabel* einfahrt_winkel_anzeige_ = nullptr;
    QLabel* einfahrt_freigabe_anzeige_ = nullptr;
    QLabel* einfahrt_bewegungen_anzeige_ = nullptr;
    QLabel* einfahrt_status_anzeige_ = nullptr;

    // -------------------------------------
    // Sensoren und Aktoren - Ausfahrt
    // -------------------------------------

    QLabel* ausfahrt_sensor_anzeige_ = nullptr;
    QLabel* ausfahrt_motor_anzeige_ = nullptr;
    QLabel* ausfahrt_winkel_anzeige_ = nullptr;
    QLabel* ausfahrt_freigabe_anzeige_ = nullptr;
    QLabel* ausfahrt_bewegungen_anzeige_ = nullptr;

    // -------------------------------------
    // Praesenzsensoren der Stellplaetze
    // -------------------------------------

    std::vector<QLabel*> praesenz_anzeigen_;

    // -------------------------------------
    // GUI-Bereiche erstellen
    // -------------------------------------

    QWidget* einfahrtBereichErstellen();
    QWidget* grundrissBereichErstellen();
    QWidget* scannerBereichErstellen();
    QWidget* protokollBereichErstellen();
    QWidget* berichtBereichErstellen();
    QWidget* ausfahrtBereichErstellen();

    // Sensor- und Aktorbereich
    QWidget* sensorBereichErstellen();

    // -------------------------------------
    // Hilfsfunktionen
    // -------------------------------------

    const Ticket& ausgewaehltesTicket() const;

    void routeAnzeigen(const Ticket& ticket);
    void ledAnzeigen(LEDFarbe farbe);
    void freieStellplaetzeAnzeigen();
    void fahrzeugEntfernen(int stellplatz);
    void ausfahrtSchrankeAnzeigen(bool offen);

    // Sensorwerte und Aktorwerte aktualisieren
    void sensorAnzeigenAktualisieren();
};

#endif // PARKHAUSFENSTER_H
