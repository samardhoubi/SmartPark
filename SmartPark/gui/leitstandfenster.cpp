#include "leitstandfenster.h"
#include "grundrisswidget.h"
#include "zeitformat.h"
#include "zufahrtfenster.h"

#include <QButtonGroup>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QSpinBox>
#include <QSplitter>
#include <QStatusBar>
#include <QTabWidget>
#include <QTableWidget>
#include <QVBoxLayout>

#include <functional>
#include <stdexcept>

namespace {
const int MELDUNG_MS = 6000;

enum Spalte { KENNZEICHEN, ORT, ZIEL, STELLPLATZ, TICKET, ANZAHL_SPALTEN };

std::function<void(QtMsgType, const QString&)> protokoll_ziel;
QtMessageHandler vorheriger_handler;

bool istEigeneMeldung(const QMessageLogContext& kontext)
{
    return kontext.category == QStringLiteral("default");
}

void protokollHandler(QtMsgType typ, const QMessageLogContext& kontext, const QString& text)
{
    if (protokoll_ziel && istEigeneMeldung(kontext)) {
        protokoll_ziel(typ, text);
    }
    vorheriger_handler(typ, kontext, text);
}

QString ortText(FahrzeugOrt ort)
{
    switch (ort) {
    case FahrzeugOrt::AnEinfahrt:
        return "an der Einfahrt";
    case FahrzeugOrt::Unterwegs:
        return "faehrt im Parkhaus";
    case FahrzeugOrt::Geparkt:
        return "geparkt";
    case FahrzeugOrt::WartetAufAusfahrt:
        return "faehrt zur Ausfahrt";
    case FahrzeugOrt::AnAusfahrt:
        return "an der Ausfahrt";
    }
    return "";
}

QString stellplatzText(int stellplatz)
{
    return stellplatz == Parkbetrieb::KEIN_STELLPLATZ ? "-" : QString::number(stellplatz);
}

QString euro(double betrag)
{
    return QString("%1 EUR").arg(betrag, 0, 'f', 2).replace('.', ',');
}

QString fahrzeugText(Parkhaus& parkhaus, const std::string& kennzeichen, Parkbetrieb::Zeitpunkt jetzt)
{
    QString text = "Fahrzeug: <b>" + QString::fromStdString(kennzeichen) + "</b>";
    try {
        const Ticket& ticket = parkhaus.getVerwaltung().getTicketVerwaltung().gueltigesTicketZuKennzeichen(kennzeichen);
        const auto minuten = std::chrono::duration_cast<std::chrono::minutes>(jetzt - ticket.getErstellungsZeit()).count();
        text += QString(" - Ticket %1 (fuer Stellplatz %2)<br>Einfahrt: %3 - Parkdauer: %4 h %5 min - aktuelle Gebuehr: %6")
                    .arg(QString::fromStdString(ticket.getQrCode()),
                         QString::fromStdString(ticket.getZugewiesenerStellplatz()),
                         QString::fromStdString(zeitText(ticket.getErstellungsZeit())))
                    .arg(minuten / 60).arg(minuten % 60)
                    .arg(euro(Bezahlautomat::parkgebuehrBerechnen(ticket.getErstellungsZeit(), jetzt)));
    } catch (const std::exception&) {
        text += " - kein gueltiges Ticket";
    }
    return text;
}

QPushButton* knopf(const QString& text, QWidget& empfaenger, const std::function<void()>& aktion)
{
    auto* button = new QPushButton(text);
    QObject::connect(button, &QPushButton::clicked, &empfaenger, aktion);
    return button;
}
}

LeitstandFenster::LeitstandFenster()
    : QMainWindow(),
    betrieb_(),
    zufahrt_fenster_(),
    grundriss_(new GrundrissWidget(betrieb_.getParkhaus())),
    ebenen_auswahl_(new QButtonGroup(this)),
    hub_anzeige_(new QLabel()),
    uhr_anzeige_(new QLabel()),
    statistik_anzeige_(new QLabel()),
    fahrzeug_tabelle_(new QTableWidget(0, ANZAHL_SPALTEN)),
    stellplatz_auswahl_(new QSpinBox()),
    protokoll_(new QPlainTextEdit()),
    berichte_(new QPlainTextEdit()),
    fehler_beschreibung_(new QLineEdit()),
    stellplatz_info_(new QLabel()),
    ausgewaehlter_stellplatz_(GrundrissWidget::KEIN_STELLPLATZ)
{
    betrieb_.bestandEinlesen();
    zufahrt_fenster_ = std::make_unique<ZufahrtFenster>(betrieb_);

    auto* tabs = new QTabWidget();
    tabs->addTab(fahrzeugBereichErstellen(), "Fahrzeuge");
    tabs->addTab(protokoll_, "Protokoll");
    tabs->addTab(berichtBereichErstellen(), "Berichte");

    auto* teiler = new QSplitter();
    teiler->addWidget(grundrissBereichErstellen());
    teiler->addWidget(tabs);
    teiler->setStretchFactor(0, 3);
    teiler->setStretchFactor(1, 2);

    auto* zentrum = new QWidget();
    auto* layout = new QVBoxLayout(zentrum);
    layout->addWidget(kopfzeileErstellen());
    layout->addWidget(teiler, 1);
    setCentralWidget(zentrum);
    setWindowTitle(QString::fromStdString("SmartPark - Leitstand - " + betrieb_.getParkhaus().getName()));

    connect(&betrieb_, &Parkbetrieb::zustandGeaendert, this, &LeitstandFenster::aktualisieren);
    connect(&betrieb_, &Parkbetrieb::meldung, this, &LeitstandFenster::meldungAnzeigen);
    connect(grundriss_, &GrundrissWidget::stellplatzAngeklickt, this, &LeitstandFenster::stellplatzGewaehlt);
    connect(grundriss_, &GrundrissWidget::ebeneGewechselt, this, &LeitstandFenster::ebeneGewaehlt);
    connect(fahrzeug_tabelle_, &QTableWidget::itemSelectionChanged, this, &LeitstandFenster::fahrzeugGewaehlt);

    zufahrt_fenster_->show();
    protokollUmleiten();
    qInfo("%s", betrieb_.getParkhaus().zustandsuebersicht().c_str());
    aktualisieren();
}

LeitstandFenster::~LeitstandFenster()
{
    protokoll_ziel = {};
    qInstallMessageHandler(vorheriger_handler);
}

void LeitstandFenster::protokollUmleiten()
{
    protokoll_ziel = [this](QtMsgType typ, const QString& text) {
        const QString zeit = QString::fromStdString(zeitText(betrieb_.getZeit(), "%H:%M"));
        const QString farbe = typ == QtInfoMsg ? "black" : "#c0392b";
        protokoll_->appendHtml(QString("<span style='color:%1'>%2 %3</span>")
                                   .arg(farbe, zeit, text.toHtmlEscaped()));
    };
    vorheriger_handler = qInstallMessageHandler(protokollHandler);
}

QWidget* LeitstandFenster::kopfzeileErstellen()
{
    auto* kopf = new QGroupBox("Parkhaus");
    auto* layout = new QHBoxLayout(kopf);
    hub_anzeige_->setStyleSheet("background:#111; color:#2ecc71; font: bold 16pt monospace; padding:4px 12px;");
    uhr_anzeige_->setStyleSheet("font: bold 12pt;");

    layout->addWidget(hub_anzeige_);
    layout->addWidget(uhr_anzeige_);
    layout->addSpacing(12);
    layout->addStretch();
    layout->addWidget(statistik_anzeige_);
    layout->addWidget(knopf("Ein-/Ausfahrt-Fenster", *this, [this] { zufahrt_fenster_->show(); zufahrt_fenster_->raise(); }));
    return kopf;
}

QWidget* LeitstandFenster::grundrissBereichErstellen()
{
    auto* bereich = new QWidget();
    auto* layout = new QVBoxLayout(bereich);
    auto* ebenen = new QHBoxLayout();
    for (int ebene = 0; ebene < RoutenPlanung::getAnzahlEbenen(); ++ebene) {
        auto* button = new QPushButton(QString("Ebene %1").arg(ebene));
        button->setCheckable(true);
        button->setChecked(ebene == 0);
        ebenen_auswahl_->addButton(button, ebene);
        ebenen->addWidget(button);
    }
    ebenen->addStretch();
    connect(ebenen_auswahl_, &QButtonGroup::idClicked, grundriss_, &GrundrissWidget::ebeneSetzen);

    auto* info_rahmen = new QGroupBox("Stellplatz");
    auto* info_layout = new QVBoxLayout(info_rahmen);
    stellplatz_info_->setWordWrap(true);
    stellplatz_info_->setTextFormat(Qt::RichText);
    stellplatz_info_->setText("Bitte einen Stellplatz im Grundriss anklicken.");
    info_layout->addWidget(stellplatz_info_);

    layout->addLayout(ebenen);
    layout->addWidget(grundriss_, 1);
    layout->addWidget(info_rahmen);
    layout->addWidget(GrundrissWidget::legendeErstellen());
    return bereich;
}

QWidget* LeitstandFenster::fahrzeugBereichErstellen()
{
    auto* bereich = new QWidget();
    auto* layout = new QVBoxLayout(bereich);
    fahrzeug_tabelle_->setHorizontalHeaderLabels({"Kennzeichen", "Ort", "Reserviert", "Steht auf", "Ticket"});
    fahrzeug_tabelle_->setSelectionBehavior(QAbstractItemView::SelectRows);
    fahrzeug_tabelle_->setStyleSheet("QTableWidget::item:selected { background: #2980b9; color: white; }");
    fahrzeug_tabelle_->setSelectionMode(QAbstractItemView::SingleSelection);
    fahrzeug_tabelle_->setEditTriggers(QAbstractItemView::NoEditTriggers);
    fahrzeug_tabelle_->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    fahrzeug_tabelle_->horizontalHeader()->setSectionResizeMode(ORT, QHeaderView::Stretch);
    fahrzeug_tabelle_->verticalHeader()->setVisible(false);

    stellplatz_auswahl_->setRange(1, RoutenPlanung::getAnzahlStellplaetze());
    auto* aktionen = new QHBoxLayout();
    aktionen->addWidget(new QLabel("Stellplatz:"));
    aktionen->addWidget(stellplatz_auswahl_);
    aktionen->addWidget(knopf("Einparken", *this, [this] { einparken(); }));
    aktionen->addWidget(knopf("Ausparken", *this, [this] { ausparken(); }));
    aktionen->addWidget(knopf("Zur Ausfahrt", *this, [this] { zurAusfahrt(); }));

    auto* hinweis = new QLabel("Fahrzeug waehlen, Stellplatz eingeben oder im Grundriss anklicken. "
                               "Ein anderer als der reservierte (gruene) Stellplatz loest den Alarm aus.");
    hinweis->setWordWrap(true);
    layout->addWidget(fahrzeug_tabelle_, 1);
    layout->addLayout(aktionen);
    layout->addWidget(hinweis);
    return bereich;
}

QWidget* LeitstandFenster::berichtBereichErstellen()
{
    auto* bereich = new QWidget();
    auto* layout = new QVBoxLayout(bereich);
    berichte_->setReadOnly(true);
    protokoll_->setReadOnly(true);
    fehler_beschreibung_->setPlaceholderText("z.B. Schranke Ausfahrt klemmt");

    auto* melden = new QHBoxLayout();
    melden->addWidget(fehler_beschreibung_, 1);
    melden->addWidget(knopf("Fehler melden", *this, [this] { fehlerMelden(); }));

    layout->addWidget(berichte_, 1);
    layout->addLayout(melden);
    layout->addWidget(knopf("Berichte in berichte.txt speichern", *this, [this] { berichteSpeichern(); }));
    return bereich;
}

void LeitstandFenster::aktualisieren()
{
    Parkhaus& parkhaus = betrieb_.getParkhaus();
    const ParkhausVerwaltung& verwaltung = parkhaus.getVerwaltung();
    const QString anzeige = QString::fromStdString(verwaltung.getHub().getAnzeigeText());
    hub_anzeige_->setText(anzeige);
    hub_anzeige_->setStyleSheet(QString("background:#111; color:%1; font: bold 16pt monospace; padding:4px 12px;")
                                    .arg(anzeige == "BESETZT" ? "#e74c3c" : "#2ecc71"));
    uhr_anzeige_->setText(QString::fromStdString(zeitText(betrieb_.getZeit())));
    statistik_anzeige_->setText(QString("Umsatz: %1 | abgelehnte Zahlungen: %2")
                                    .arg(euro(verwaltung.getZahlungsVerwaltung().getUmsatz()))
                                    .arg(verwaltung.getZahlungsVerwaltung().getAnzahlAbgelehnt()));
    tabelleFuellen();
    berichteAnzeigen();
    ebenenKnoepfeAktualisieren();
    stellplatzInfoAnzeigen();
    grundriss_->update();
}

void LeitstandFenster::tabelleFuellen()
{
    const QString gewaehlt = gewaehltesKennzeichen();
    const auto& fahrzeuge = betrieb_.getFahrzeuge();
    fahrzeug_tabelle_->blockSignals(true);
    fahrzeug_tabelle_->setRowCount(static_cast<int>(fahrzeuge.size()));
    int zeile = 0;
    for (const auto& eintrag : fahrzeuge) {
        const Fahrzeug& fahrzeug = eintrag.second;
        const bool falsch = fahrzeug.stellplatz != Parkbetrieb::KEIN_STELLPLATZ
                            && fahrzeug.stellplatz != fahrzeug.ziel_stellplatz;
        const QStringList werte = {fahrzeug.kennzeichen, ortText(fahrzeug.ort), stellplatzText(fahrzeug.ziel_stellplatz),
                                   stellplatzText(fahrzeug.stellplatz), fahrzeug.qr_code};
        for (int spalte = 0; spalte < ANZAHL_SPALTEN; ++spalte) {
            auto* zelle = new QTableWidgetItem(werte.at(spalte));
            if (falsch) {
                zelle->setForeground(QColor(231, 76, 60));
            }
            fahrzeug_tabelle_->setItem(zeile, spalte, zelle);
        }
        if (fahrzeug.kennzeichen == gewaehlt) {
            fahrzeug_tabelle_->selectRow(zeile);
        }
        ++zeile;
    }
    fahrzeug_tabelle_->blockSignals(false);
}

void LeitstandFenster::berichteAnzeigen()
{
    QString text;
    for (const Bericht& bericht : betrieb_.getParkhaus().getVerwaltung().getBerichtVerwaltung().getBerichte()) {
        text += QString::fromStdString(bericht.getDatum() + "  [" + bericht.getFehlerTyp() + "]  "
                                       + bericht.getBeschreibung()) + "\n";
    }
    if (berichte_->toPlainText() != text) {
        berichte_->setPlainText(text);
    }
}

QString LeitstandFenster::gewaehltesKennzeichen() const
{
    const auto auswahl = fahrzeug_tabelle_->selectedItems();
    if (auswahl.isEmpty()) {
        return "";
    }
    return fahrzeug_tabelle_->item(auswahl.first()->row(), KENNZEICHEN)->text();
}

void LeitstandFenster::routeAnzeigen(const Fahrzeug& fahrzeug)
{
    grundriss_->routeLoeschen();
    if (fahrzeug.qr_code.isEmpty()) {
        return;
    }
    try {
        const Ticket& ticket = betrieb_.getParkhaus().getVerwaltung().getTicketVerwaltung()
        .ticketZuQrCode(fahrzeug.qr_code.toStdString());
        RoutenPlanung planung(ticket);
        if (planung.routeBerechnen()) {
            grundriss_->routeSetzen(planung.getPfad());
            const int ziel_ebene = planung.getPfad().back().ebene;
            grundriss_->ebeneSetzen(ziel_ebene);
            ebenen_auswahl_->button(ziel_ebene)->setChecked(true);
        }
    } catch (const std::out_of_range& fehler) {
        qWarning("Keine Route: %s", fehler.what());
    }
}

void LeitstandFenster::fahrzeugGewaehlt()
{
    const QString kennzeichen = gewaehltesKennzeichen();
    const auto gefunden = betrieb_.getFahrzeuge().find(kennzeichen);

    if (gefunden == betrieb_.getFahrzeuge().end()) {
        grundriss_->routeLoeschen();
        return;
    }

    const Fahrzeug& fahrzeug = gefunden->second;

    if (fahrzeug.ziel_stellplatz != Parkbetrieb::KEIN_STELLPLATZ) {
        stellplatz_auswahl_->setValue(fahrzeug.ziel_stellplatz);
    }

    // Wenn das Fahrzeug zur Ausfahrt faehrt:
    // die gespeicherte Route zum Ausgang anzeigen.
    if (fahrzeug.ort == FahrzeugOrt::WartetAufAusfahrt
        || fahrzeug.ort == FahrzeugOrt::AnAusfahrt) {

        if (ausfahrt_start_plaetze_.contains(kennzeichen)
            && !fahrzeug.qr_code.isEmpty()) {

            try {
                const Ticket& ticket =
                    betrieb_.getParkhaus().getVerwaltung().getTicketVerwaltung()
                        .ticketZuQrCode(fahrzeug.qr_code.toStdString());

                RoutenPlanung planung(ticket);

                if (planung.routeZurAusfahrtBerechnen(
                        ausfahrt_start_plaetze_.value(kennzeichen))) {

                    grundriss_->routeSetzen(planung.getPfad());

                    const int ziel_ebene = planung.getPfad().back().ebene;
                    grundriss_->ebeneSetzen(ziel_ebene);
                    ebenen_auswahl_->button(ziel_ebene)->setChecked(true);
                } else {
                    grundriss_->routeLoeschen();
                }

            } catch (const std::out_of_range& fehler) {
                qWarning("Keine Ausfahrtsroute: %s", fehler.what());
                grundriss_->routeLoeschen();
            }

        } else {
            grundriss_->routeLoeschen();
        }

    } else {
        // Normale Route: Einfahrt -> Stellplatz
        routeAnzeigen(fahrzeug);
    }

    const int stellplatz =
        fahrzeug.stellplatz != Parkbetrieb::KEIN_STELLPLATZ
            ? fahrzeug.stellplatz
            : fahrzeug.ziel_stellplatz;

    if (stellplatz != Parkbetrieb::KEIN_STELLPLATZ) {
        ausgewaehlter_stellplatz_ = stellplatz;
        grundriss_->auswahlSetzen(stellplatz);

        if (fahrzeug.ort != FahrzeugOrt::WartetAufAusfahrt
            && fahrzeug.ort != FahrzeugOrt::AnAusfahrt) {
            ebeneGewaehlt(GrundrissWidget::ebeneVon(stellplatz));
        }

        stellplatzInfoAnzeigen();
    }
}

void LeitstandFenster::stellplatzGewaehlt(int stellplatz)
{
    stellplatz_auswahl_->setValue(stellplatz);
    ausgewaehlter_stellplatz_ = stellplatz;
    grundriss_->auswahlSetzen(stellplatz);
    stellplatzInfoAnzeigen();

    const QString geparkt = QString::fromStdString(
        betrieb_.getParkhaus().getVerwaltung().getParkplatzVerwaltung().getGeparktesKennzeichen(stellplatz));
    if (!geparkt.isEmpty()) {
        fahrzeugInListeWaehlen(geparkt);
    }
}

void LeitstandFenster::fahrzeugInListeWaehlen(const QString& kennzeichen)
{
    for (int zeile = 0; zeile < fahrzeug_tabelle_->rowCount(); ++zeile) {
        QTableWidgetItem* zelle = fahrzeug_tabelle_->item(zeile, KENNZEICHEN);
        if (zelle->text() == kennzeichen) {
            fahrzeug_tabelle_->selectRow(zeile);
            fahrzeug_tabelle_->scrollToItem(zelle, QAbstractItemView::PositionAtCenter);
            return;
        }
    }
}

void LeitstandFenster::ebeneGewaehlt(int ebene)
{
    grundriss_->ebeneSetzen(ebene);
    ebenen_auswahl_->button(ebene)->setChecked(true);
}

void LeitstandFenster::ebenenKnoepfeAktualisieren()
{
    const ParkplatzVerwaltung& plaetze = betrieb_.getParkhaus().getVerwaltung().getParkplatzVerwaltung();
    std::vector<int> frei(static_cast<std::size_t>(RoutenPlanung::getAnzahlEbenen()), 0);
    for (int stellplatz = 1; stellplatz <= plaetze.getAnzahl(); ++stellplatz) {
        if (plaetze.getStatus(stellplatz) == StellplatzStatus::Frei) {
            ++frei[static_cast<std::size_t>(GrundrissWidget::ebeneVon(stellplatz))];
        }
    }
    for (int ebene = 0; ebene < RoutenPlanung::getAnzahlEbenen(); ++ebene) {
        ebenen_auswahl_->button(ebene)->setText(
            QString("Ebene %1 - %2 frei").arg(ebene).arg(frei[static_cast<std::size_t>(ebene)]));
    }
}

void LeitstandFenster::stellplatzInfoAnzeigen()
{
    if (ausgewaehlter_stellplatz_ == GrundrissWidget::KEIN_STELLPLATZ) {
        return;
    }
    Parkhaus& parkhaus = betrieb_.getParkhaus();
    const ParkplatzVerwaltung& plaetze = parkhaus.getVerwaltung().getParkplatzVerwaltung();
    const PraesenzSensor& sensor = parkhaus.getPraesenzSensor(ausgewaehlter_stellplatz_);

    QString text = QString("<b>Ebene %1, %2</b> - %3, LED %4%5")
                       .arg(sensor.getEbene())
                       .arg(QString::fromStdString(sensor.getBereich()),
                            QString::fromStdString(plaetze.stellplatzStatusZeigen(ausgewaehlter_stellplatz_)),
                            QString::fromStdString(ledFarbeText(sensor.getLEDFarbe())),
                            sensor.LEDBlinkt() ? " (blinkt)" : "");
    const std::string& kennzeichen = plaetze.getGeparktesKennzeichen(ausgewaehlter_stellplatz_);
    if (!kennzeichen.empty()) {
        text += "<br>" + fahrzeugText(parkhaus, kennzeichen, betrieb_.getZeit());
    }
    if (sensor.istAlarmAktiv()) {
        text += "<br><span style='color:#c0392b'><b>ALARM: Fahrzeug steht auf einem fremden Stellplatz!</b></span>";
    }
    stellplatz_info_->setText(text);
}

void LeitstandFenster::einparken()
{
    betrieb_.einparken(gewaehltesKennzeichen(), stellplatz_auswahl_->value());
}

void LeitstandFenster::ausparken()
{
    const QString kennzeichen = gewaehltesKennzeichen();

    if (betrieb_.ausparken(kennzeichen)) {
        ausfahrt_start_plaetze_.remove(kennzeichen);
        grundriss_->routeLoeschen();
    }
}
void LeitstandFenster::zurAusfahrt()
{
    const QString kennzeichen = gewaehltesKennzeichen();

    const auto gefunden = betrieb_.getFahrzeuge().find(kennzeichen);

    if (gefunden == betrieb_.getFahrzeuge().end()) {
        return;
    }

    const Fahrzeug& fahrzeug = gefunden->second;

    const int start_stellplatz = fahrzeug.stellplatz;

    if (start_stellplatz == Parkbetrieb::KEIN_STELLPLATZ
        || fahrzeug.qr_code.isEmpty()) {
        return;
    }

    try {
        const Ticket& ticket =
            betrieb_.getParkhaus().getVerwaltung().getTicketVerwaltung()
                .ticketZuQrCode(fahrzeug.qr_code.toStdString());

        RoutenPlanung planung(ticket);

        if (!planung.routeZurAusfahrtBerechnen(start_stellplatz)) {
            return;
        }

        const auto pfad = planung.getPfad();

        if (betrieb_.zurAusfahrtFahren(kennzeichen)) {
            ausfahrt_start_plaetze_.insert(kennzeichen, start_stellplatz);

            grundriss_->routeSetzen(pfad);

            const int ziel_ebene = pfad.back().ebene;
            grundriss_->ebeneSetzen(ziel_ebene);
            ebenen_auswahl_->button(ziel_ebene)->setChecked(true);
        }

    } catch (const std::out_of_range& fehler) {
        qWarning("Keine Ausfahrtsroute: %s", fehler.what());
    }
}

void LeitstandFenster::meldungAnzeigen(const QString& text, bool fehler)
{
    statusBar()->setStyleSheet(fehler ? "color:#c0392b; font-weight:bold;" : "");
    statusBar()->showMessage(text, MELDUNG_MS);
}

void LeitstandFenster::berichteSpeichern()
{
    BerichtVerwaltung& berichte = betrieb_.getParkhaus().getVerwaltung().getBerichtVerwaltung();
    const std::size_t anzahl = berichte.getAnzahlUngespeichert();
    if (berichte.BerichtSpeichern()) {
        meldungAnzeigen(QString("%1 neue Berichte in berichte.txt gespeichert.").arg(anzahl), false);
    } else {
        meldungAnzeigen("Berichte konnten nicht gespeichert werden.", true);
    }
}

void LeitstandFenster::fehlerMelden()
{
    const QString beschreibung = fehler_beschreibung_->text().trimmed();
    if (beschreibung.isEmpty()) {
        meldungAnzeigen("Bitte zuerst den Fehler beschreiben.", true);
        return;
    }
    betrieb_.getParkhaus().getVerwaltung().getBerichtVerwaltung().BerichtErstellen(
        zeitText(betrieb_.getZeit()), "Manuelle Meldung", beschreibung.toStdString());
    fehler_beschreibung_->clear();
    berichteAnzeigen();
}
