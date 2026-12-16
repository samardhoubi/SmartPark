#include "zufahrtfenster.h"
#include "parkbetrieb.h"
#include "schrankendetailfenster.h"
#include "zufahrtwidget.h"

#include <QComboBox>
#include <QFontDatabase>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>

namespace {
const int FENSTER_BREITE = 1100;
const int FENSTER_HOEHE = 820;

enum Testkarte { GUELTIG, UNGUELTIG, NICHT_GEDECKT };
const Karte GUELTIGE_KARTE = {"4111 1111 1111 1111", 12, 2099, 500.0};
const Karte UNGUELTIGE_KARTE = {"5555 5555 5555 4444", 1, 2020, 500.0};
const Karte UNGEDECKTE_KARTE = {"5555 5555 5555 4444", 12, 2099, 1.0};

QColor ledFarbe(LEDFarbe farbe)
{
    switch (farbe) {
    case LEDFarbe::Gruen:
        return QColor(46, 204, 113);
    case LEDFarbe::Rot:
        return QColor(231, 76, 60);
    case LEDFarbe::Gelb:
        return QColor(241, 196, 15);
    case LEDFarbe::Aus:
        return Qt::darkGray;
    }
    return Qt::darkGray;
}
}

ZufahrtFenster::ZufahrtFenster(Parkbetrieb& betrieb)
    : QWidget(),
      betrieb_(betrieb),
      zufahrt_(new ZufahrtWidget()),
      kennzeichen_eingabe_(new QLineEdit()),
      zufall_button_(new QPushButton("Zufaellig")),
      vorfahren_button_(new QPushButton("Fahrzeug faehrt vor")),
      ticket_button_(new QPushButton("Ticket ziehen")),
      einfahrt_durchfahren_button_(new QPushButton("Durchfahren")),
      wenden_button_(new QPushButton("Wenden (abbrechen)")),
      ticket_anzeige_(new QLabel()),
      fahrzeug_auswahl_(new QComboBox()),
      zur_ausfahrt_button_(new QPushButton("Zur Ausfahrt fahren")),
      warteschlange_anzeige_(new QLabel()),
      scannen_button_(new QPushButton("Ticket einstecken (QR scannen)")),
      methode_auswahl_(new QComboBox()),
      karten_auswahl_(new QComboBox()),
      bezahlen_button_(new QPushButton("Karte vorhalten / bezahlen")),
      ausfahrt_durchfahren_button_(new QPushButton("Durchfahren")),
      detail_button_(new QPushButton("Schranke im Detail")),
      detail_fenster_(std::make_unique<SchrankenDetailFenster>(betrieb))
{
    auto* bedienung = new QHBoxLayout();
    bedienung->addWidget(einfahrtBereichErstellen());
    bedienung->addWidget(ausfahrtBereichErstellen());

    auto* layout = new QVBoxLayout(this);
    layout->addWidget(zufahrt_, 1);
    layout->addWidget(detail_button_);
    layout->addLayout(bedienung);
    setWindowTitle("SmartPark - Ein- und Ausfahrt (Hardware)");
    resize(FENSTER_BREITE, FENSTER_HOEHE);

    connect(&betrieb_, &Parkbetrieb::zustandGeaendert, this, &ZufahrtFenster::aktualisieren);
    connect(detail_button_, &QPushButton::clicked, this, [this] {
        detail_fenster_->show();
        detail_fenster_->raise();
    });
    connect(zufall_button_, &QPushButton::clicked, this, &ZufahrtFenster::zufallsKennzeichenEintragen);
    connect(vorfahren_button_, &QPushButton::clicked, this, &ZufahrtFenster::fahrzeugVorfahren);
    connect(ticket_button_, &QPushButton::clicked, &betrieb_, &Parkbetrieb::ticketZiehen);
    connect(einfahrt_durchfahren_button_, &QPushButton::clicked, &betrieb_, &Parkbetrieb::einfahrtDurchfahren);
    connect(wenden_button_, &QPushButton::clicked, &betrieb_, &Parkbetrieb::einfahrtAbbrechen);
    connect(zur_ausfahrt_button_, &QPushButton::clicked, this, &ZufahrtFenster::zurAusfahrtFahren);
    connect(scannen_button_, &QPushButton::clicked, &betrieb_, &Parkbetrieb::ticketScannen);
    connect(bezahlen_button_, &QPushButton::clicked, this, &ZufahrtFenster::bezahlen);
    connect(ausfahrt_durchfahren_button_, &QPushButton::clicked, &betrieb_, &Parkbetrieb::ausfahrtDurchfahren);

    zufallsKennzeichenEintragen();
    aktualisieren();
}

ZufahrtFenster::~ZufahrtFenster() = default;

QWidget* ZufahrtFenster::einfahrtBereichErstellen()
{
    auto* gruppe = new QGroupBox("Einfahrt (untere Spur)");
    auto* layout = new QVBoxLayout(gruppe);

    auto* kennzeichen_zeile = new QHBoxLayout();
    kennzeichen_eingabe_->setPlaceholderText("z.B. B-AB 1234 oder AB-123-CD");
    kennzeichen_zeile->addWidget(kennzeichen_eingabe_, 1);
    kennzeichen_zeile->addWidget(zufall_button_);

    auto* knoepfe = new QHBoxLayout();
    knoepfe->addWidget(ticket_button_);
    knoepfe->addWidget(einfahrt_durchfahren_button_);
    knoepfe->addWidget(wenden_button_);

    ticket_anzeige_->setFont(QFontDatabase::systemFont(QFontDatabase::FixedFont));
    ticket_anzeige_->setWordWrap(true);
    ticket_anzeige_->setAlignment(Qt::AlignTop | Qt::AlignLeft);

    layout->addWidget(new QLabel("Kennzeichen (jedes Land; ??? = verschmutzt, nicht lesbar):"));
    layout->addLayout(kennzeichen_zeile);
    layout->addWidget(vorfahren_button_);
    layout->addLayout(knoepfe);
    layout->addWidget(new QLabel("Ticket:"));
    layout->addWidget(ticket_anzeige_, 1);
    return gruppe;
}

QWidget* ZufahrtFenster::ausfahrtBereichErstellen()
{
    auto* gruppe = new QGroupBox("Ausfahrt (obere Spur)");
    auto* layout = new QVBoxLayout(gruppe);

    for (Zahlungsmethode methode : {Zahlungsmethode::NFC, Zahlungsmethode::Kreditkarte,
                                    Zahlungsmethode::Debitkarte, Zahlungsmethode::SmartphoneWallet}) {
        methode_auswahl_->addItem(QString::fromStdString(Zahlung::methodeText(methode)), static_cast<int>(methode));
    }
    karten_auswahl_->addItem("Gueltige Karte (12/2099)");
    karten_auswahl_->addItem("Ungueltige Karte (abgelaufen 01/2020)");
    karten_auswahl_->addItem("Nicht gedeckt (1,00 EUR verfuegbar)");

    auto* auswahl_zeile = new QHBoxLayout();
    auswahl_zeile->addWidget(fahrzeug_auswahl_, 1);
    auswahl_zeile->addWidget(zur_ausfahrt_button_);

    auto* zahlung_zeile = new QHBoxLayout();
    zahlung_zeile->addWidget(methode_auswahl_);
    zahlung_zeile->addWidget(karten_auswahl_, 1);

    auto* knoepfe = new QHBoxLayout();
    knoepfe->addWidget(bezahlen_button_);
    knoepfe->addWidget(ausfahrt_durchfahren_button_);

    layout->addWidget(new QLabel("1. Fahrzeug im Parkhaus waehlen - es faehrt zum Bezahlautomaten:"));
    layout->addLayout(auswahl_zeile);
    layout->addWidget(warteschlange_anzeige_);
    layout->addWidget(new QLabel("2. Ticket in den QR-Scanner stecken:"));
    layout->addWidget(scannen_button_);
    layout->addWidget(new QLabel("3. Zahlungsart und Karte waehlen, bezahlen, durchfahren:"));
    layout->addLayout(zahlung_zeile);
    layout->addLayout(knoepfe);
    layout->addStretch();
    return gruppe;
}

void ZufahrtFenster::aktualisieren()
{
    zufahrt_->anzeigetafelSetzen(
        QString::fromStdString(betrieb_.getParkhaus().getVerwaltung().getHub().getAnzeigeText()));
    einfahrtAktualisieren();
    ausfahrtAktualisieren();
}

void ZufahrtFenster::einfahrtAktualisieren()
{
    Parkhaus& parkhaus = betrieb_.getParkhaus();
    const QString kennzeichen = betrieb_.getEinfahrtKennzeichen();
    const bool hat_fahrzeug = !kennzeichen.isEmpty();
    const bool schranke_offen = parkhaus.getEinfahrtSchranke().istOffen();

    zufahrt_->einfahrtSetzen(kennzeichen, schranke_offen, parkhaus.getEinfahrtSensor().fahrzeugErkennen(),
                             parkhaus.getEinfahrtSchliessSensor().fahrzeugErkennen(),
                             Kamera::kennzeichenLesbar(kennzeichen.toStdString()), hat_fahrzeug && schranke_offen);
    ticket_anzeige_->setText(betrieb_.getLetzterTicketText());

    vorfahren_button_->setEnabled(betrieb_.istEinfahrtFrei());
    ticket_button_->setEnabled(hat_fahrzeug && !schranke_offen);
    einfahrt_durchfahren_button_->setEnabled(hat_fahrzeug && schranke_offen);
    wenden_button_->setEnabled(hat_fahrzeug && !schranke_offen);
}

void ZufahrtFenster::ausfahrtAktualisieren()
{
    Parkhaus& parkhaus = betrieb_.getParkhaus();
    const QString kennzeichen = betrieb_.getAusfahrtKennzeichen();
    const bool hat_fahrzeug = !kennzeichen.isEmpty();
    const bool schranke_offen = parkhaus.getAusfahrtSchranke().istOffen();
    const bool ticket_gescannt = parkhaus.getVerwaltung().hatOffeneAusfahrt();

    zufahrt_->ausfahrtSetzen(kennzeichen, schranke_offen, parkhaus.getAusfahrtSensor().fahrzeugErkennen(),
                             parkhaus.getAusfahrtSchliessSensor().fahrzeugErkennen(),
                             Kamera::kennzeichenLesbar(kennzeichen.toStdString()), betrieb_.getAusfahrtDisplay(),
                             ledFarbe(parkhaus.getQRScanner().getLEDFarbe()));
    fahrzeugAuswahlFuellen();
    warteschlange_anzeige_->setText(QString("Am Bezahlautomaten: %1    Warten dahinter: %2")
                                        .arg(hat_fahrzeug ? kennzeichen : "-").arg(betrieb_.getAnzahlWartend()));

    zur_ausfahrt_button_->setEnabled(fahrzeug_auswahl_->count() > 0);
    scannen_button_->setEnabled(hat_fahrzeug && !ticket_gescannt && !schranke_offen);
    bezahlen_button_->setEnabled(ticket_gescannt);
    ausfahrt_durchfahren_button_->setEnabled(hat_fahrzeug && schranke_offen);
}

void ZufahrtFenster::fahrzeugAuswahlFuellen()
{
    QStringList kennzeichen;
    for (const auto& eintrag : betrieb_.getFahrzeuge()) {
        const FahrzeugOrt ort = eintrag.second.ort;
        if (ort == FahrzeugOrt::Geparkt || ort == FahrzeugOrt::Unterwegs) {
            kennzeichen << eintrag.first;
        }
    }
    QStringList bisher;
    for (int index = 0; index < fahrzeug_auswahl_->count(); ++index) {
        bisher << fahrzeug_auswahl_->itemText(index);
    }
    if (bisher == kennzeichen) {
        return;
    }
    const QString gewaehlt = fahrzeug_auswahl_->currentText();
    fahrzeug_auswahl_->clear();
    fahrzeug_auswahl_->addItems(kennzeichen);
    fahrzeug_auswahl_->setCurrentText(gewaehlt);
}

void ZufahrtFenster::zufallsKennzeichenEintragen()
{
    kennzeichen_eingabe_->setText(betrieb_.zufaelligesKennzeichen());
}

void ZufahrtFenster::fahrzeugVorfahren()
{
    if (betrieb_.fahrzeugKommtAnEinfahrt(kennzeichen_eingabe_->text().trimmed())) {
        zufallsKennzeichenEintragen();
    }
}

void ZufahrtFenster::zurAusfahrtFahren()
{
    betrieb_.zurAusfahrtFahren(fahrzeug_auswahl_->currentText());
}

Karte ZufahrtFenster::gewaehlteKarte() const
{
    switch (karten_auswahl_->currentIndex()) {
    case UNGUELTIG:
        return UNGUELTIGE_KARTE;
    case NICHT_GEDECKT:
        return UNGEDECKTE_KARTE;
    default:
        return GUELTIGE_KARTE;
    }
}

void ZufahrtFenster::bezahlen()
{
    const auto methode = static_cast<Zahlungsmethode>(methode_auswahl_->currentData().toInt());
    betrieb_.bezahlen(methode, gewaehlteKarte());
}
