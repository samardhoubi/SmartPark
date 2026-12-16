#include "parkhausfenster.h"
#include "grundrisswidget.h"
#include "RoutenPlanung.h"
#include "Ticket.h"
#include <QInputDialog>
#include <QComboBox>
#include <QFontDatabase>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QSpinBox>
#include <QVBoxLayout>
#include <QFile>
#include <QTextStream>
#include <algorithm>
#include <functional>
#include <stdexcept>
#include <QDate>
#include <QLineEdit>
#include <QFile>
#include <QTextStream>
#include <QMessageBox>
#include <QDir>
#include <QDebug>
#include <QCheckBox>
#include <QDialog>
#include <QGridLayout>
#include <QScrollArea>
#include <QTabWidget>

namespace {

// Leitet qInfo()/qWarning() der Fachklassen zusaetzlich in das Protokollfenster um.
std::function<void(const QString&)> protokoll_ausgabe;
QtMessageHandler vorheriger_handler;

void protokollHandler(QtMsgType typ, const QMessageLogContext& kontext, const QString& text)
{
    if (protokoll_ausgabe) {
        protokoll_ausgabe(typ == QtWarningMsg ? "WARNUNG: " + text : text);
    }
    if (vorheriger_handler) {
        vorheriger_handler(typ, kontext, text);
    }
}

const int LED_GROESSE = 48;
const double PARKGEBUEHR = 5.00;            // TODO: nach Parkdauer berechnen

QString ledStil(const QString& farbe)
{
    return QString("background-color: %1; border: 2px solid #555; border-radius: %2px;")
    .arg(farbe)
        .arg(LED_GROESSE / 2);
}

}  // namespace

ParkhausFenster::ParkhausFenster()
    : QMainWindow(),
    parkhaus_verwaltung_(),
    parkplatz_verwaltung_(),
    bericht_verwaltung_(),
    einfahrt_schranke_(),
    ausfahrt_schranke_(SchrankenTyp::Ausfahrt),
    zahlungs_verwaltung_(),
    bezahlautomat_(&zahlungs_verwaltung_, &ausfahrt_schranke_),
    ticket_verwaltung_(parkhaus_verwaltung_),
    ticket_automat_(parkhaus_verwaltung_, einfahrt_schranke_, ausfahrt_schranke_),
    ticket_button_(new QPushButton("Ticket ziehen")),
    frei_anzeige_(new QLabel()),
    ticket_anzeige_(new QLabel("Noch kein Ticket gezogen.")),
    grundriss_(new GrundrissWidget()),
    ticket_auswahl_(new QComboBox()),
    stellplatz_auswahl_(new QSpinBox()),
    parken_button_(new QPushButton("Fahrzeug parkt")),
    scannen_button_(new QPushButton("QR-Code scannen")),
    led_anzeige_(new QLabel()),
    scanner_meldung_(new QLabel("Warte auf Fahrzeug.")),
    protokoll_(new QPlainTextEdit())
    , bericht_erstellen_button_(new QPushButton("Bericht erstellen"))
    , bericht_speichern_button_(new QPushButton("Berichte speichern"))
    , bericht_anzeigen_button_(new QPushButton("Berichte anzeigen"))
    , bericht_ausgabe_(new QPlainTextEdit())
{
    const int anzahl = RoutenPlanung::getAnzahlStellplaetze();
    for (int stellplatz = 1; stellplatz <= anzahl; ++stellplatz) {
        parkhaus_verwaltung_.increaseAnzahl();
        sensoren_.emplace_back();
        qr_scanner_.push_back(std::make_unique<QRScanner>(parkhaus_verwaltung_, sensoren_.back()));
    }

    auto* oben = new QHBoxLayout();
    oben->addWidget(einfahrtBereichErstellen());
    oben->addWidget(grundrissBereichErstellen(), 1);
    oben->addWidget(scannerBereichErstellen());
    oben->addWidget(ausfahrtBereichErstellen());

    auto* zentral = new QWidget();
    auto* layout = new QVBoxLayout(zentral);
    layout->addLayout(oben, 1);
    layout->addWidget(sensorBereichErstellen());
    auto* tabs = new QTabWidget();
    tabs->addTab(protokollBereichErstellen(), "Protokoll");
    tabs->addTab(berichtBereichErstellen(), "Berichte");
    layout->addWidget(tabs);
    auto* scroll = new QScrollArea();
    scroll->setWidgetResizable(true);
    scroll->setWidget(zentral);
    setCentralWidget(scroll);
    setWindowTitle("SmartPark - Einfahrt, Parken und Ausfahrt");

    protokoll_ausgabe = [this](const QString& text) { protokoll_->appendPlainText(text); };
    vorheriger_handler = qInstallMessageHandler(protokollHandler);

    freieStellplaetzeAnzeigen();
    ledAnzeigen(LEDFarbe::Gruen);
    sensorAnzeigenAktualisieren();
}

ParkhausFenster::~ParkhausFenster()
{
    qInstallMessageHandler(vorheriger_handler);
    protokoll_ausgabe = {};
}

// ---------------------------------------------------------------
// Aufbau der Oberflaeche
// ---------------------------------------------------------------

QWidget* ParkhausFenster::einfahrtBereichErstellen()
{
    auto* gruppe = new QGroupBox("Einfahrt - Ticketautomat");
    auto* layout = new QVBoxLayout(gruppe);

    ticket_anzeige_->setFont(QFontDatabase::systemFont(QFontDatabase::FixedFont));
    ticket_anzeige_->setWordWrap(true);
    ticket_anzeige_->setMinimumWidth(260);
    ticket_anzeige_->setAlignment(Qt::AlignTop | Qt::AlignLeft);

    layout->addWidget(ticket_button_);
    layout->addWidget(frei_anzeige_);
    layout->addWidget(ticket_anzeige_, 1);

    connect(ticket_button_, &QPushButton::clicked, this, &ParkhausFenster::ticketZiehen);
    return gruppe;
}

QWidget* ParkhausFenster::grundrissBereichErstellen()
{
    auto* gruppe = new QGroupBox("Grundriss mit Route");
    auto* layout = new QVBoxLayout(gruppe);

    auto* ebenen_leiste = new QHBoxLayout();
    for (int ebene = 0; ebene < RoutenPlanung::getAnzahlEbenen(); ++ebene) {
        auto* button = new QPushButton(QString("Ebene %1").arg(ebene));
        button->setCheckable(true);
        button->setAutoExclusive(true);
        ebenen_leiste->addWidget(button);
        ebenen_buttons_.push_back(button);
        connect(button, &QPushButton::clicked, this, [this, ebene]() { ebeneAnzeigen(ebene); });
    }
    ebenen_leiste->addStretch();
    ebenen_buttons_.front()->setChecked(true);

    layout->addLayout(ebenen_leiste);
    layout->addWidget(grundriss_, 1);
    layout->addWidget(GrundrissWidget::legendeErstellen());
    return gruppe;
}

QWidget* ParkhausFenster::scannerBereichErstellen()
{
    auto* gruppe = new QGroupBox("Stellplatz - QR-Scanner");
    auto* layout = new QVBoxLayout(gruppe);

    stellplatz_auswahl_->setRange(1, RoutenPlanung::getAnzahlStellplaetze());
    led_anzeige_->setFixedSize(LED_GROESSE, LED_GROESSE);
    scanner_meldung_->setWordWrap(true);

    layout->addWidget(new QLabel("Ticket des Fahrers:"));
    layout->addWidget(ticket_auswahl_);
    layout->addWidget(new QLabel("Fahrzeug parkt auf Stellplatz:"));
    layout->addWidget(stellplatz_auswahl_);
    layout->addWidget(parken_button_);
    layout->addWidget(scannen_button_);
    layout->addSpacing(12);
    layout->addWidget(new QLabel("LED am Stellplatz:"));
    layout->addWidget(led_anzeige_, 0, Qt::AlignHCenter);
    layout->addWidget(scanner_meldung_);
    layout->addStretch();

    parken_button_->setEnabled(false);
    scannen_button_->setEnabled(false);

    connect(parken_button_, &QPushButton::clicked, this, &ParkhausFenster::fahrzeugParkt);
    connect(scannen_button_, &QPushButton::clicked, this, &ParkhausFenster::qrCodeScannen);
    connect(ticket_auswahl_, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &ParkhausFenster::ticketAuswaehlen);
    return gruppe;
}

QWidget* ParkhausFenster::protokollBereichErstellen()
{
    auto* gruppe = new QGroupBox("Protokoll (qInfo / qWarning der Fachklassen)");
    auto* layout = new QVBoxLayout(gruppe);
    protokoll_->setReadOnly(true);
    protokoll_->setFont(QFontDatabase::systemFont(QFontDatabase::FixedFont));
    protokoll_->setMaximumHeight(160);
    layout->addWidget(protokoll_);
    return gruppe;
}
QWidget* ParkhausFenster::berichtBereichErstellen()
{
    auto* gruppe = new QGroupBox("Berichtverwaltung");
    auto* layout = new QVBoxLayout(gruppe);

    bericht_ausgabe_->setReadOnly(true);

    layout->addWidget(bericht_erstellen_button_);
    layout->addWidget(bericht_speichern_button_);
    layout->addWidget(bericht_anzeigen_button_);
    layout->addWidget(bericht_ausgabe_);

    connect(bericht_erstellen_button_, &QPushButton::clicked,
            this, &ParkhausFenster::berichtErstellen);

    connect(bericht_speichern_button_, &QPushButton::clicked,
            this, &ParkhausFenster::berichtSpeichern);

    connect(bericht_anzeigen_button_, &QPushButton::clicked,
            this, &ParkhausFenster::berichtAnzeigen);

    return gruppe;
}
QWidget* ParkhausFenster::ausfahrtBereichErstellen()
{
    auto* gruppe = new QGroupBox("Ausfahrt - Bezahlautomat");
    auto* layout = new QVBoxLayout(gruppe);

    ausfahrt_ticket_auswahl_ = new QComboBox();
    zahlungsmethode_auswahl_ = new QComboBox();
    bezahlen_button_ = new QPushButton("Bezahlen");
    ausfahrt_schranke_anzeige_ = new QLabel();
    ausfahrt_meldung_ = new QLabel("Warte auf Fahrzeug.");

    // Eintrag 0 ohne Zahlungsmethode: so laesst sich der Fehlerfall (Zahlung abgelehnt) zeigen
    zahlungsmethode_auswahl_->addItems({"- bitte waehlen -", "Karte", "NFC"});
    ausfahrt_schranke_anzeige_->setAlignment(Qt::AlignCenter);
    ausfahrt_schranke_anzeige_->setMinimumHeight(36);
    ausfahrt_meldung_->setWordWrap(true);

    layout->addWidget(new QLabel("Ticket des Fahrers:"));
    layout->addWidget(ausfahrt_ticket_auswahl_);
    layout->addWidget(new QLabel(QString("Parkgebuehr: %1 EUR").arg(PARKGEBUEHR, 0, 'f', 2)));
    layout->addWidget(new QLabel("Zahlungsmethode:"));
    layout->addWidget(zahlungsmethode_auswahl_);
    layout->addWidget(bezahlen_button_);
    layout->addSpacing(12);
    layout->addWidget(new QLabel("Ausfahrtsschranke:"));
    layout->addWidget(ausfahrt_schranke_anzeige_);
    layout->addWidget(ausfahrt_meldung_);
    layout->addStretch();

    connect(bezahlen_button_, &QPushButton::clicked, this, &ParkhausFenster::bezahlen);
    return gruppe;
}

// ---------------------------------------------------------------
// Ablauf: UC #2 Ticket anfragen, UC #6 QR-Code scannen, UC #7 Stellplatz bestaetigen
// ---------------------------------------------------------------

void ParkhausFenster::ticketZiehen()
{
    if (!einfahrt_sensor_.getStatus() || !einfahrt_sensor_.fahrzeugErkennen()
        || einfahrt_schranke_.istOffen()) return;
    if (!parkhaus_verwaltung_.hasFreeSpot()) {
        QMessageBox::warning(this, "Parkhaus voll", "Es sind keine Stellplaetze mehr frei.");
        return;
    }

    const int stellplatz = parkplatz_verwaltung_.stellplatzZuweisen();
    if (stellplatz < 1) return;
    ticket_verwaltung_.setZielPunkt(std::to_string(stellplatz));
    try {
        const Ticket& ticket = ticket_verwaltung_.TicketErstellen();
        if (!ticket_automat_.ticketAusgabe(ticket)) {
            parkplatz_verwaltung_.stellplatzFreigeben(stellplatz);
            return;
        }
        einfahrt_schranke_.freigabeErteilen();
        einfahrt_schranke_.oeffnenAnfordern();
        parkhaus_verwaltung_.decreaseAnzahl();

        tickets_.push_back(&ticket);
        ticket_auswahl_->addItem(QString::fromStdString(ticket.getQrCode()));
        ausfahrt_ticket_auswahl_->addItem(QString::fromStdString(ticket.getQrCode()));
        ticket_auswahl_->setCurrentIndex(ticket_auswahl_->count() - 1);
        stellplatz_auswahl_->setValue(stellplatz);
        freieStellplaetzeAnzeigen();
    } catch (const std::runtime_error& fehler) {
        parkplatz_verwaltung_.stellplatzFreigeben(stellplatz);
        QMessageBox::critical(this, "Kein Ticket", fehler.what());
    }
}

void ParkhausFenster::fahrzeugParkt()
{
    const Ticket& ticket = ausgewaehltesTicket();
    const int stellplatz = stellplatz_auswahl_->value();

    if (ticket.getStatus() != TicketStatus::Gueltig) {
        scanner_meldung_->setText("Ticket bereits entwertet.");
        return;
    }
    if (!sensoren_[stellplatz - 1].getStatus() || sensoren_[stellplatz - 1].belegungErkennen()) {
        scanner_meldung_->setText("Stellplatz belegt oder Sensor ausgefallen.");
        return;
    }

    // Faehrt das Fahrzeug von einem anderen Platz weg (Umparken), wird dieser wieder frei.
    const auto alte_position = fahrzeug_position_.find(ticket.getQrCode());
    if (alte_position != fahrzeug_position_.end() && alte_position->second != stellplatz) {
        fahrzeugEntfernen(alte_position->second);
    }

    fahrzeug_position_[ticket.getQrCode()] = stellplatz;
    sensoren_[stellplatz - 1].setBelegt(true);
    ebeneAnzeigen(RoutenPlanung::ebeneVonStellplatz(std::to_string(stellplatz)));
    ledAnzeigen(qr_scanner_[stellplatz - 1]->getLEDFarbe());
    scanner_meldung_->setText(QString("Fahrzeug steht auf Stellplatz %1.\nBitte QR-Code scannen.")
                                  .arg(stellplatz));
    scannen_button_->setEnabled(true);
}

void ParkhausFenster::qrCodeScannen()
{
    const Ticket& ticket = ausgewaehltesTicket();
    const auto position = fahrzeug_position_.find(ticket.getQrCode());
    if (position == fahrzeug_position_.end()) {
        scanner_meldung_->setText("Dieses Fahrzeug steht noch auf keinem Stellplatz.");
        return;
    }

    QRScanner& scanner = *qr_scanner_[position->second - 1];
    const bool bestaetigt = scanner.QRCodeScan(ticket) && scanner.bestaetigung();

    ledAnzeigen(scanner.getLEDFarbe());
    sensorAnzeigenAktualisieren();
    if (bestaetigt) {
        scanner_meldung_->setText("Stellplatz bestaetigt. Gute Fahrt!");
    } else {
        scanner_meldung_->setText(QString("Falscher Stellplatz!\nZugewiesen ist Stellplatz %1 - "
                                          "bitte umparken.")
                                      .arg(QString::fromStdString(ticket.getZugewiesenerStellplatz())));
    }
}

void ParkhausFenster::ticketAuswaehlen(int index)
{
    if (index < 0 || index >= static_cast<int>(tickets_.size())) {
        return;
    }

    const Ticket& ticket = *tickets_[index];
    ticket_anzeige_->setText(QString::fromStdString(ticket_automat_.ticketDrucken(ticket)));
    routeAnzeigen(ticket);
    parken_button_->setEnabled(true);
    scannen_button_->setEnabled(fahrzeug_position_.count(ticket.getQrCode()) > 0);
}

// ---------------------------------------------------------------
// Hilfsfunktionen
// ---------------------------------------------------------------

const Ticket& ParkhausFenster::ausgewaehltesTicket() const
{
    return *tickets_.at(ticket_auswahl_->currentIndex());
}

void ParkhausFenster::routeAnzeigen(const Ticket& ticket)
{
    RoutenPlanung planung(ticket);
    if (planung.routeBerechnen()) {
        grundriss_->routeSetzen(planung.getPfad(), std::stoi(ticket.getZugewiesenerStellplatz()));
        ebeneAnzeigen(RoutenPlanung::ebeneVonStellplatz(ticket.getZugewiesenerStellplatz()));
    }
}

void ParkhausFenster::ebeneAnzeigen(int ebene)
{
    grundriss_->ebeneSetzen(ebene);
    ebenen_buttons_.at(ebene)->setChecked(true);
}

void ParkhausFenster::ledAnzeigen(LEDFarbe farbe)
{
    switch (farbe) {
    case LEDFarbe::Gruen:
        led_anzeige_->setStyleSheet(ledStil("#2ecc71"));
        break;
    case LEDFarbe::Rot:
        led_anzeige_->setStyleSheet(ledStil("#e74c3c"));
        break;
    case LEDFarbe::Gelb:
        led_anzeige_->setStyleSheet(ledStil("#f1c40f"));
        break;
    }
}

void ParkhausFenster::freieStellplaetzeAnzeigen()
{
    // Nur gueltige Tickets belegen einen Stellplatz; ein entwertetes Ticket (Ausfahrt) gibt ihn frei.
    const auto gueltige_tickets = std::count_if(tickets_.begin(), tickets_.end(), [](const Ticket* ticket) {
        return ticket->getStatus() == TicketStatus::Gueltig;
    });
    const int frei = RoutenPlanung::getAnzahlStellplaetze() - static_cast<int>(gueltige_tickets);
    frei_anzeige_->setText(QString("Freie Stellplaetze: %1").arg(frei));
    sensorAnzeigenAktualisieren();
}

void ParkhausFenster::fahrzeugEntfernen(int stellplatz)
{
    sensoren_[stellplatz - 1].setBelegt(false);
    ledAnzeigen(LEDFarbe::Gruen);
}

void ParkhausFenster::ausfahrtSchrankeAnzeigen(bool offen)
{
    const QString farbe = offen ? "#2ecc71" : "#e74c3c";
    ausfahrt_schranke_anzeige_->setText(offen ? "OFFEN" : "ZU");
    ausfahrt_schranke_anzeige_->setStyleSheet(
        QString("background-color: %1; color: white; font-weight: bold; border-radius: 6px;")
            .arg(farbe));
}


void ParkhausFenster::bezahlen()
{
    if (!ausfahrt_sensor_.getStatus() || !ausfahrt_sensor_.fahrzeugErkennen()
        || ausfahrt_schranke_.istOffen()) return;
    const int index = ausfahrt_ticket_auswahl_->currentIndex();
    if (index < 0 || index >= static_cast<int>(tickets_.size())) {
        ausfahrt_meldung_->setText("Bitte zuerst ein Ticket ziehen.");
        return;
    }

    const Ticket& ticket = *tickets_[index];
    if (ticket.getStatus() != TicketStatus::Gueltig) {
        ausfahrt_meldung_->setText("Dieses Ticket wurde bereits bezahlt.");
        return;
    }

    const std::string methode = zahlungsmethode_auswahl_->currentIndex() == 0
                                    ? ""
                                    : zahlungsmethode_auswahl_->currentText().toStdString();

    zahlungen_.emplace_back(PARKGEBUEHR, methode);
    bezahlautomat_.kartenzahlungNFCVerarbeiten();

    if (!bezahlautomat_.zahlungsbestaetigungSchicken(&zahlungen_.back())) {
        ausfahrt_meldung_->setText("Zahlung abgelehnt.\nBitte eine Zahlungsmethode waehlen.");
        return;
    }

    // Der Bezahlautomat kann die Schranke bereits direkt geoeffnet haben.
    ausfahrt_schranke_.freigabeErteilen();
    if (!ausfahrt_schranke_.istOffen()) ausfahrt_schranke_.oeffnenAnfordern();

    // Ticket entwerten und Stellplatz wieder freigeben
    ticket_verwaltung_.ticketEntwerten(ticket.getQrCode());
    parkplatz_verwaltung_.stellplatzFreigeben(std::stoi(ticket.getZugewiesenerStellplatz()));
    parkhaus_verwaltung_.increaseAnzahl();

    const auto position = fahrzeug_position_.find(ticket.getQrCode());
    if (position != fahrzeug_position_.end()) {
        fahrzeugEntfernen(position->second);
        fahrzeug_position_.erase(position);
    }

    freieStellplaetzeAnzeigen();
    sensorAnzeigenAktualisieren();
    ausfahrt_meldung_->setText(QString("Zahlung bestaetigt (%1 EUR).\nGute Fahrt!")
                                   .arg(PARKGEBUEHR, 0, 'f', 2));

    // Schliessen erst, wenn die Induktionsschleife wieder frei ist.
}

void ParkhausFenster::berichtErstellen()
{
    bool ok;

    QString datum = QInputDialog::getText(
        this, "Bericht erstellen", "Datum:", QLineEdit::Normal,
        QDate::currentDate().toString("dd.MM.yyyy"), &ok);

    if (!ok) return;

    QString fehlerTyp = QInputDialog::getText(
        this, "Bericht erstellen", "Fehlertyp:", QLineEdit::Normal,
        "", &ok);

    if (!ok || fehlerTyp.isEmpty()) return;

    QString beschreibung = QInputDialog::getMultiLineText(
        this, "Bericht erstellen", "Beschreibung:", "", &ok);

    if (!ok || beschreibung.isEmpty()) return;

    bericht_verwaltung_.BerichtErstellen(
        datum.toStdString(),
        fehlerTyp.toStdString(),
        beschreibung.toStdString()
        );

    bericht_ausgabe_->appendPlainText(
        "Neuer Bericht:\nDatum: " + datum +
        "\nFehlertyp: " + fehlerTyp +
        "\nBeschreibung: " + beschreibung);
}

void ParkhausFenster::berichtSpeichern()
{
    bericht_verwaltung_.BerichtSpeichern();

    QMessageBox::information(
        this,
        "Erfolg",
        "Berichte wurden gespeichert.");
}



void ParkhausFenster::berichtAnzeigen()
{
    QFile datei(QDir::current().filePath("berichte.txt"));

    qDebug() << "Berichte-Datei:" << datei.fileName();

    if (!datei.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        bericht_ausgabe_->setPlainText(
            "Keine gespeicherten Berichte gefunden.");
        return;
    }

    QTextStream in(&datei);
    bericht_ausgabe_->setPlainText(in.readAll());

    datei.close();

}

// Messwerte und Bedienelemente der Simulation
QWidget* ParkhausFenster::sensorBereichErstellen()
{
    auto* bereich = new QWidget();
    auto* layout = new QVBoxLayout(bereich);
    layout->setContentsMargins(0, 0, 0, 0);
    auto* spuren = new QHBoxLayout();
    layout->addLayout(spuren);

    auto spurErstellen = [this, spuren](const QString& titel, NaeherungSensor& sensor,
                                        Schranke& schranke, QLabel*& messwert,
                                        QLabel*& motor, QLabel*& winkel, QLabel*& freigabe,
                                        QLabel*& bewegungen, QLabel* status) {
        auto* gruppe = new QGroupBox(titel);
        spuren->addWidget(gruppe);
        auto* g = new QGridLayout(gruppe);
        auto* fahrzeug = new QCheckBox("Fahrzeug im Bereich");
        auto* ausfall = new QCheckBox("Sensorausfall");
        fahrzeug->setToolTip("Bei Ankunft markieren und nach der Durchfahrt wieder abwaehlen.");
        g->addWidget(fahrzeug, 0, 0);
        g->addWidget(ausfall, 0, 1);
        g->addWidget(messwert = new QLabel(), 1, 0);
        g->addWidget(freigabe = new QLabel(), 1, 1);
        g->addWidget(motor = new QLabel(), 2, 0);
        g->addWidget(bewegungen = new QLabel(), 2, 1);
        g->addWidget(winkel = new QLabel(), 3, 0);
        if (status) g->addWidget(status, 3, 1);

        // Der Empfaenger wertet nur gueltige Freimeldungen aus.
        sensor.setEmpfaenger([this, &schranke, titel](bool aktiv, bool belegt) {
            if (aktiv && !belegt) {
                if (schranke.istOffen()) schranke.schliessenAnfordern();
                if (!schranke.istOffen()) schranke.freigabeEntziehen();
                if (&schranke == &ausfahrt_schranke_ && !schranke.istOffen())
                    ausfahrt_meldung_->setText("Warte auf Fahrzeug.");
            }
            qInfo().noquote() << titel << (aktiv ? (belegt ? "belegt" : "frei") : "Ausfall");
            sensorAnzeigenAktualisieren();
        });
        connect(fahrzeug, &QCheckBox::toggled, this, [&sensor](bool belegt) {
            sensor.setBelegt(belegt);
        });
        connect(ausfall, &QCheckBox::toggled, this, [&sensor](bool defekt) {
            sensor.setStatus(!defekt);
        });
    };

    einfahrt_status_anzeige_ = new QLabel();
    spurErstellen("Einfahrt | Ticketautomat", einfahrt_sensor_, einfahrt_schranke_,
                  einfahrt_sensor_anzeige_, einfahrt_motor_anzeige_, einfahrt_winkel_anzeige_,
                  einfahrt_freigabe_anzeige_, einfahrt_bewegungen_anzeige_, einfahrt_status_anzeige_);
    // Der Status der Ausfahrt steht bereits direkt am Bezahlautomaten.
    spurErstellen("Ausfahrt | Bezahlautomat", ausfahrt_sensor_, ausfahrt_schranke_,
                  ausfahrt_sensor_anzeige_, ausfahrt_motor_anzeige_, ausfahrt_winkel_anzeige_,
                  ausfahrt_freigabe_anzeige_, ausfahrt_bewegungen_anzeige_, nullptr);

    auto* anzeigen = new QPushButton("Alle Stellplatzsensoren und LEDs anzeigen");
    layout->addWidget(anzeigen);
    auto* dialog = new QDialog(this);
    dialog->setWindowTitle("Praesenzsensoren | 0 = frei, 1 = belegt");
    auto* raster = new QGridLayout(dialog);
    std::map<int, int> zeilen;
    for (int platz = 1; platz <= int(sensoren_.size()); ++platz) {
        const int ebene = RoutenPlanung::ebeneVonStellplatz(std::to_string(platz));
        if (zeilen[ebene] == 0)
            raster->addWidget(new QLabel(QString("<b>Ebene %1</b>").arg(ebene)), 0, ebene);
        auto* label = new QLabel();
        label->setMinimumWidth(210);
        raster->addWidget(label, ++zeilen[ebene], ebene);
        praesenz_anzeigen_.push_back(label);
        sensoren_[platz - 1].setEmpfaenger([this, platz](bool aktiv, bool belegt) {
            if (aktiv) {
                grundriss_->belegungSetzen(platz, belegt);
                auto& scanner = *qr_scanner_[platz - 1];
                if (belegt) scanner.belegungEmpfangen(std::to_string(platz));
                else scanner.LEDLeuchtet(LEDFarbe::Gruen);
            }
            sensorAnzeigenAktualisieren();
        });
    }
    connect(anzeigen, &QPushButton::clicked, this, [dialog]() {
        dialog->show();
        dialog->raise();
        dialog->activateWindow();
    });
    return bereich;
}

void ParkhausFenster::sensorAnzeigenAktualisieren()
{
    auto anzeigen = [](NaeherungSensor& sensor, const Schranke& schranke,
                       QLabel* wert, QLabel* motor, QLabel* winkel,
                       QLabel* freigabe, QLabel* bewegungen) {
        const QString zustand = !sensor.getStatus() ? "Ausfall" :
                                    sensor.fahrzeugErkennen() ? "1 (belegt)" : "0 (frei)";
        wert->setText("Schleife: " + zustand);
        motor->setText("Letzte Richtung: " + QString::fromStdString(schranke.getMotorText()));
        winkel->setText(QString("Winkel: %1 Grad").arg(schranke.getWinkel()));
        freigabe->setText(QString("Freigabe: %1").arg(int(schranke.hatFreigabe())));
        bewegungen->setText(QString("Bewegungen: %1").arg(schranke.getAnzahlBewegungen()));
    };
    anzeigen(einfahrt_sensor_, einfahrt_schranke_, einfahrt_sensor_anzeige_,
             einfahrt_motor_anzeige_, einfahrt_winkel_anzeige_, einfahrt_freigabe_anzeige_,
             einfahrt_bewegungen_anzeige_);
    anzeigen(ausfahrt_sensor_, ausfahrt_schranke_, ausfahrt_sensor_anzeige_,
             ausfahrt_motor_anzeige_, ausfahrt_winkel_anzeige_, ausfahrt_freigabe_anzeige_,
             ausfahrt_bewegungen_anzeige_);
    einfahrt_status_anzeige_->setText(einfahrt_schranke_.istOffen() ? "Schranke: OFFEN" : "Schranke: ZU");
    ausfahrtSchrankeAnzeigen(ausfahrt_schranke_.istOffen());

    ticket_button_->setEnabled(einfahrt_sensor_.getStatus() && einfahrt_sensor_.fahrzeugErkennen()
                               && !einfahrt_schranke_.istOffen() && parkhaus_verwaltung_.hasFreeSpot());
    bezahlen_button_->setEnabled(ausfahrt_sensor_.getStatus() && ausfahrt_sensor_.fahrzeugErkennen()
                                 && !ausfahrt_schranke_.istOffen() && !tickets_.empty());

    for (std::size_t i = 0; i < praesenz_anzeigen_.size(); ++i) {
        auto& sensor = sensoren_[i];
        const bool aktiv = sensor.getStatus();
        const bool belegt = sensor.belegungErkennen();
        const QString wert = !aktiv ? "Ausfall" : belegt ? "1 belegt" : "0 frei";
        const auto led = qr_scanner_[i]->getLEDFarbe();
        const QString farbe = led == LEDFarbe::Gruen ? "Gruen" : led == LEDFarbe::Gelb ? "Gelb" : "Rot";
        auto* label = praesenz_anzeigen_[i];
        label->setText(QString("P%1    %2    LED: %3").arg(int(i + 1), 2, 10, QChar('0')).arg(wert, farbe));
        label->setStyleSheet(QString("padding: 4px; color: #162536; background: %1;")
                                 .arg(!aktiv ? "#ffd0cc" : belegt ? "#ffe5ad" : "#cef3e5"));
    }
}
