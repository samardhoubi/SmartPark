#ifndef PARKHAUSFENSTER_H
#define PARKHAUSFENSTER_H

#include "QRScanner.h"
#include "TicketAutomat.h"
#include "TicketVerwaltung.h"
#include "parkhausverwaltung.h"
#include "parkplatzverwaltung.h"
#include "praesenzsensor.h"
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

// Hauptfenster: Einfahrt (Ticketautomat), Grundriss mit Route, QR-Scanner am Stellplatz
// und Ausfahrt (Bezahlautomat).
// Die Fachklassen werden hier nur benutzt, die Logik bleibt in den Fachklassen.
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
    // Fachklassen (Reihenfolge wichtig: Referenzen muessen vorher existieren)
    ParkhausVerwaltung parkhaus_verwaltung_;
    ParkplatzVerwaltung parkplatz_verwaltung_;
    BerichtVerwaltung bericht_verwaltung_;
    Schranke einfahrt_schranke_;
    Schranke ausfahrt_schranke_;
    ZahlungsVerwaltung zahlungs_verwaltung_;
    Bezahlautomat bezahlautomat_;                            // braucht zahlungs_verwaltung_ und ausfahrt_schranke_
    std::deque<Zahlung> zahlungen_;                          // deque: Zeiger in ZahlungsVerwaltung bleiben gueltig
    TicketVerwaltung ticket_verwaltung_;
    TicketAutomat ticket_automat_;
    std::deque<PraesenzSensor> sensoren_;                    // ein Sensor pro Stellplatz (deque: Referenzen bleiben gueltig)
    std::vector<std::unique_ptr<QRScanner>> qr_scanner_;     // ein Scanner pro Stellplatz
    std::vector<const Ticket*> tickets_;                     // ausgegebene Tickets
    std::map<std::string, int> fahrzeug_position_;           // QR-Code -> Stellplatz

    // Oberflaeche
    QPushButton* ticket_button_;
    QLabel* frei_anzeige_;
    QLabel* ticket_anzeige_;
    GrundrissWidget* grundriss_;
    std::vector<QPushButton*> ebenen_buttons_;
    QComboBox* ticket_auswahl_;
    QSpinBox* stellplatz_auswahl_;
    QPushButton* parken_button_;
    QPushButton* scannen_button_;
    QPushButton* bericht_erstellen_button_;
    QPushButton* bericht_speichern_button_;
    QPushButton* bericht_anzeigen_button_;
    QPlainTextEdit* bericht_ausgabe_;
    QLabel* led_anzeige_;
    QLabel* scanner_meldung_;
    QPlainTextEdit* protokoll_;
    QComboBox* ausfahrt_ticket_auswahl_;
    QComboBox* zahlungsmethode_auswahl_;
    QPushButton* bezahlen_button_;
    QLabel* ausfahrt_schranke_anzeige_;
    QLabel* ausfahrt_meldung_;

    QWidget* einfahrtBereichErstellen();
    QWidget* grundrissBereichErstellen();
    QWidget* scannerBereichErstellen();
    QWidget* protokollBereichErstellen();
    QWidget* berichtBereichErstellen();
    QWidget* ausfahrtBereichErstellen();

    const Ticket& ausgewaehltesTicket() const;
    void routeAnzeigen(const Ticket& ticket);
    void ledAnzeigen(LEDFarbe farbe);
    void freieStellplaetzeAnzeigen();
    void fahrzeugEntfernen(int stellplatz);
    void ausfahrtSchrankeAnzeigen(bool offen);

};

#endif // PARKHAUSFENSTER_H
