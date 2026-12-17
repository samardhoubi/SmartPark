#ifndef LEITSTANDFENSTER_H
#define LEITSTANDFENSTER_H
#include <QHash>

#include "parkbetrieb.h"

#include <QMainWindow>

#include <memory>

class GrundrissWidget;
class QButtonGroup;
class QLabel;
class QLineEdit;
class QPlainTextEdit;
class QSpinBox;
class QTableWidget;
class ZufahrtFenster;

// Leitstand: Grundriss, Fahrzeugliste, Protokoll und Berichte.
class LeitstandFenster : public QMainWindow
{
    Q_OBJECT

public:
    LeitstandFenster();
    ~LeitstandFenster() override;

private slots:
    void aktualisieren();
    void fahrzeugGewaehlt();
    void stellplatzGewaehlt(int stellplatz);
    void ebeneGewaehlt(int ebene);
    void einparken();
    void ausparken();
    void zurAusfahrt();
    void meldungAnzeigen(const QString& text, bool fehler);
    void berichteSpeichern();
    void fehlerMelden();

private:
    Parkbetrieb betrieb_;
    std::unique_ptr<ZufahrtFenster> zufahrt_fenster_;

    QHash<QString, int> ausfahrt_start_plaetze_;

    GrundrissWidget* grundriss_;
    QButtonGroup* ebenen_auswahl_;
    QLabel* hub_anzeige_;
    QLabel* uhr_anzeige_;
    QLabel* statistik_anzeige_;
    QTableWidget* fahrzeug_tabelle_;
    QSpinBox* stellplatz_auswahl_;
    QPlainTextEdit* protokoll_;
    QPlainTextEdit* berichte_;
    QLineEdit* fehler_beschreibung_;
    QLabel* stellplatz_info_;
    int ausgewaehlter_stellplatz_;

    QWidget* kopfzeileErstellen();
    QWidget* grundrissBereichErstellen();
    QWidget* fahrzeugBereichErstellen();
    QWidget* berichtBereichErstellen();
    void protokollUmleiten();

    QString gewaehltesKennzeichen() const;
    void tabelleFuellen();
    void berichteAnzeigen();
    void routeAnzeigen(const Fahrzeug& fahrzeug);
    void ebenenKnoepfeAktualisieren();
    void fahrzeugInListeWaehlen(const QString& kennzeichen);
    void stellplatzInfoAnzeigen();
};

#endif // LEITSTANDFENSTER_H
