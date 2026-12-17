#ifndef PARKBETRIEB_H
#define PARKBETRIEB_H
#include <QSoundEffect>
#include "parkhaus.h"
#include <QObject>
#include <QString>
#include <QTimer>

#include <chrono>
#include <deque>
#include <map>
#include <random>
#include <vector>

enum class FahrzeugOrt {
    AnEinfahrt,
    Unterwegs,
    Geparkt,
    WartetAufAusfahrt,
    AnAusfahrt
};

struct Fahrzeug {
    QString kennzeichen;
    QString qr_code;
    int ziel_stellplatz;
    int stellplatz;
    FahrzeugOrt ort;
};

// Verbindet die Bedienoberflaeche mit dem Parkhaus (setzt Sensoren und ruft die Steuerung auf).
class Parkbetrieb : public QObject
{
    Q_OBJECT

public:
    static constexpr int KEIN_STELLPLATZ = 0;
    using Zeitpunkt = std::chrono::system_clock::time_point;

    Parkbetrieb();

    Parkhaus& getParkhaus() { return parkhaus_; }
    Zeitpunkt getZeit() const { return zeit_; }
    const std::map<QString, Fahrzeug>& getFahrzeuge() const { return fahrzeuge_; }
    QString getEinfahrtKennzeichen() const;
    QString getAusfahrtKennzeichen() const;
    int getAnzahlWartend() const { return static_cast<int>(ausfahrt_warteschlange_.size()); }
    bool istEinfahrtFrei() const;
    bool istAusfahrtFrei() const;
    const QString& getLetzterTicketText() const { return letzter_ticket_text_; }
    const QString& getAusfahrtDisplay() const { return ausfahrt_display_; }

    QString zufaelligesKennzeichen();
    void bestandEinlesen();

    bool fahrzeugKommtAnEinfahrt(const QString& kennzeichen);
    bool ticketZiehen();
    bool einfahrtDurchfahren();
    bool einfahrtAbbrechen();

    bool einparken(const QString& kennzeichen, int stellplatz);
    bool ausparken(const QString& kennzeichen);
    bool zurAusfahrtFahren(const QString& kennzeichen);

    bool ticketScannen();
    bool bezahlen(Zahlungsmethode methode, const Karte& karte);
    bool ausfahrtDurchfahren();

signals:
    void zustandGeaendert();
    void meldung(const QString& text, bool fehler);

private slots:
    void uhrWeiterstellen();
    void einfahrtAufSchliessschleife();
    void einfahrtSchliessen();
    void ausfahrtAufSchliessschleife();
    void ausfahrtSchliessen();

private:
    Parkhaus parkhaus_;
    QSoundEffect warnSound_;
    QTimer warnSoundTimer_;
    int warnSoundCount_ = 0;
    std::map<QString, Fahrzeug> fahrzeuge_;
    std::deque<QString> ausfahrt_warteschlange_;
    Zeitpunkt zeit_;
    std::mt19937 zufall_;
    QString letzter_ticket_text_;
    QString ausfahrt_display_;
    QTimer uhr_timer_;
    QTimer einfahrt_auf_schleife_;
    QTimer einfahrt_schleife_frei_;
    QTimer ausfahrt_auf_schleife_;
    QTimer ausfahrt_schleife_frei_;
    Fahrzeug& fahrzeug(const QString& kennzeichen);
    QString kennzeichenAn(FahrzeugOrt ort) const;
    bool fehler(const QString& text);
    int zufallsZahl(int von, int bis);
    QString zufallsBuchstaben(int anzahl);
    QString deutschesKennzeichen();
    QString auslaendischesKennzeichen();
    bool fahrzeugEinfahrenLassen(const QString& kennzeichen, Zeitpunkt einfahrt, int stellplatz);
    std::vector<int> bestandsStellplaetze();
    void anAusfahrtVorfahren();
};

#endif // PARKBETRIEB_H
