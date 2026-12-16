#ifndef ZUFAHRTFENSTER_H
#define ZUFAHRTFENSTER_H

#include "zahlung.h"

#include <QWidget>

#include <memory>

class Parkbetrieb;
class QComboBox;
class QLabel;
class QLineEdit;
class QPushButton;
class SchrankenDetailFenster;
class ZufahrtWidget;

// Ein- und Ausfahrt in einem Fenster: Draufsicht und Bedienung fuer den Fahrer.
class ZufahrtFenster : public QWidget
{
    Q_OBJECT

public:
    explicit ZufahrtFenster(Parkbetrieb& betrieb);
    ~ZufahrtFenster() override;

private slots:
    void aktualisieren();
    void fahrzeugVorfahren();
    void zufallsKennzeichenEintragen();
    void zurAusfahrtFahren();
    void bezahlen();

private:
    Parkbetrieb& betrieb_;
    ZufahrtWidget* zufahrt_;

    QLineEdit* kennzeichen_eingabe_;
    QPushButton* zufall_button_;
    QPushButton* vorfahren_button_;
    QPushButton* ticket_button_;
    QPushButton* einfahrt_durchfahren_button_;
    QPushButton* wenden_button_;
    QLabel* ticket_anzeige_;

    QComboBox* fahrzeug_auswahl_;
    QPushButton* zur_ausfahrt_button_;
    QLabel* warteschlange_anzeige_;
    QPushButton* scannen_button_;
    QComboBox* methode_auswahl_;
    QComboBox* karten_auswahl_;
    QPushButton* bezahlen_button_;
    QPushButton* ausfahrt_durchfahren_button_;
    QPushButton* detail_button_;
    std::unique_ptr<SchrankenDetailFenster> detail_fenster_;

    QWidget* einfahrtBereichErstellen();
    QWidget* ausfahrtBereichErstellen();
    void einfahrtAktualisieren();
    void ausfahrtAktualisieren();
    void fahrzeugAuswahlFuellen();
    Karte gewaehlteKarte() const;
};

#endif // ZUFAHRTFENSTER_H
