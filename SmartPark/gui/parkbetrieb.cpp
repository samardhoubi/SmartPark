
#include "parkbetrieb.h"
#include "RoutenPlanung.h"
#include "zeitformat.h"

#include <QUrl>
#include <algorithm>
#include <stdexcept>
#include <string>

namespace {
const char* const PARKHAUS_NAME = "SmartPark BHT";
const char* const PARKHAUS_ADRESSE = "Luxemburger Strasse 10, 13353 Berlin";

const int UHR_INTERVALL_MS = 60000;
const int UHR_TEMPO_MINUTEN = 1;
const int AUF_SCHLIESSSCHLEIFE_MS = 550;
const int SCHLIESSSCHLEIFE_FREI_MS = 1550;
const int PROZENT = 100;

const int MIN_BESTAND_JE_EBENE = 4;
const int MAX_BESTAND_JE_EBENE = 5;
const int MIN_BESTAND_MINUTEN = 30;
const int MAX_BESTAND_MINUTEN = 30 * 60;

const std::vector<std::string> ORTSKENNUNGEN = {
    "B", "HH", "M", "K", "F", "S", "D", "L", "DD", "P", "HB", "H"
};

const int MAX_KENNZEICHEN_ZAHL = 9999;
const int E_KENNZEICHEN_PROZENT = 10;
const int AUSLAND_PROZENT = 15;

QString text(const std::string& wert)
{
    return QString::fromStdString(wert);
}

QString euro(double betrag)
{
    return QString("%1 EUR").arg(betrag, 0, 'f', 2).replace('.', ',');
}
}

Parkbetrieb::Parkbetrieb()
    : QObject(),
    parkhaus_(PARKHAUS_NAME, PARKHAUS_ADRESSE),
    fahrzeuge_{},
    ausfahrt_warteschlange_{},
    zeit_(std::chrono::system_clock::now()),
    zufall_(std::random_device{}()),
    letzter_ticket_text_(""),
    ausfahrt_display_("Willkommen"),
    warnSound_(),
    warnSoundTimer_(),
    warnSoundCount_(0),
    uhr_timer_(),
    einfahrt_auf_schleife_(),
    einfahrt_schleife_frei_(),
    ausfahrt_auf_schleife_(),
    ausfahrt_schleife_frei_()
{
    warnSound_.setSource(QUrl("qrc:/sounds/warning.wav"));
    warnSound_.setVolume(0.8);

    // Play the warning sound three times
    warnSoundTimer_.setInterval(700);

    connect(&warnSoundTimer_, &QTimer::timeout, this, [this]() {
        if (warnSoundCount_ < 3) {
            warnSound_.play();
            ++warnSoundCount_;
        }

        if (warnSoundCount_ >= 3) {
            warnSoundTimer_.stop();
        }
    });

    for (QTimer* timer : {
             &einfahrt_auf_schleife_,
             &einfahrt_schleife_frei_,
             &ausfahrt_auf_schleife_,
             &ausfahrt_schleife_frei_
         }) {
        timer->setSingleShot(true);
    }

    connect(&uhr_timer_, &QTimer::timeout,
            this, &Parkbetrieb::uhrWeiterstellen);

    connect(&einfahrt_auf_schleife_, &QTimer::timeout,
            this, &Parkbetrieb::einfahrtAufSchliessschleife);

    connect(&einfahrt_schleife_frei_, &QTimer::timeout,
            this, &Parkbetrieb::einfahrtSchliessen);

    connect(&ausfahrt_auf_schleife_, &QTimer::timeout,
            this, &Parkbetrieb::ausfahrtAufSchliessschleife);

    connect(&ausfahrt_schleife_frei_, &QTimer::timeout,
            this, &Parkbetrieb::ausfahrtSchliessen);

    uhr_timer_.start(UHR_INTERVALL_MS);
}

QString Parkbetrieb::getEinfahrtKennzeichen() const
{
    return kennzeichenAn(FahrzeugOrt::AnEinfahrt);
}

QString Parkbetrieb::getAusfahrtKennzeichen() const
{
    return kennzeichenAn(FahrzeugOrt::AnAusfahrt);
}

bool Parkbetrieb::istEinfahrtFrei() const
{
    return kennzeichenAn(FahrzeugOrt::AnEinfahrt).isEmpty()
    && !parkhaus_.getEinfahrtSchranke().istOffen();
}

bool Parkbetrieb::istAusfahrtFrei() const
{
    return kennzeichenAn(FahrzeugOrt::AnAusfahrt).isEmpty()
    && !parkhaus_.getAusfahrtSchranke().istOffen();
}

QString Parkbetrieb::kennzeichenAn(FahrzeugOrt ort) const
{
    for (const auto& eintrag : fahrzeuge_) {
        if (eintrag.second.ort == ort) {
            return eintrag.first;
        }
    }
    return "";
}

Fahrzeug& Parkbetrieb::fahrzeug(const QString& kennzeichen)
{
    return fahrzeuge_.at(kennzeichen);
}

bool Parkbetrieb::fehler(const QString& text)
{
    emit meldung(text, true);
    emit zustandGeaendert();
    return false;
}

bool Parkbetrieb::fahrzeugKommtAnEinfahrt(const QString& kennzeichen)
{
    if (!istEinfahrtFrei()) {
        return fehler("Die Einfahrt ist noch nicht frei.");
    }
    if (kennzeichen.trimmed().isEmpty()) {
        return fehler("Bitte ein Kennzeichen eingeben (z.B. ??? fuer ein verschmutztes Schild).");
    }
    if (fahrzeuge_.count(kennzeichen) > 0) {
        return fehler("Fahrzeug " + kennzeichen + " ist bereits im Parkhaus.");
    }

    fahrzeuge_[kennzeichen] = Fahrzeug{kennzeichen, "", KEIN_STELLPLATZ, KEIN_STELLPLATZ, FahrzeugOrt::AnEinfahrt};
    parkhaus_.getEinfahrtSensor().setFahrzeugErkannt(true);
    parkhaus_.getEinfahrtKamera().fahrzeugErfassen(kennzeichen.toStdString());
    letzter_ticket_text_.clear();
    emit meldung("Fahrzeug " + kennzeichen + " steht an der Einfahrt.", false);
    emit zustandGeaendert();
    return true;
}

bool Parkbetrieb::ticketZiehen()
{
    const QString kennzeichen = getEinfahrtKennzeichen();
    if (kennzeichen.isEmpty()) {
        return fehler("Kein Fahrzeug an der Einfahrt.");
    }

    try {
        const Ticket& ticket = parkhaus_.getVerwaltung().einfahrtAnfordern(zeit_);
        Fahrzeug& wagen = fahrzeug(kennzeichen);
        wagen.qr_code = text(ticket.getQrCode());
        wagen.ziel_stellplatz = std::stoi(ticket.getZugewiesenerStellplatz());
        letzter_ticket_text_ = text(parkhaus_.getTicketAutomat().ticketDrucken(ticket));
        emit meldung(QString("Ticket %1 fuer %2: Stellplatz %3 (LED gruen).")
                         .arg(wagen.qr_code, kennzeichen).arg(wagen.ziel_stellplatz), false);
    } catch (const std::exception& ausnahme) {
        return fehler(text(ausnahme.what()));
    }
    emit zustandGeaendert();
    return true;
}

bool Parkbetrieb::einfahrtDurchfahren()
{
    const QString kennzeichen = getEinfahrtKennzeichen();
    if (kennzeichen.isEmpty()) {
        return fehler("Kein Fahrzeug an der Einfahrt.");
    }
    if (!parkhaus_.getEinfahrtSchranke().istOffen()) {
        return fehler("Die Einfahrtsschranke ist geschlossen.");
    }

    fahrzeug(kennzeichen).ort = FahrzeugOrt::Unterwegs;
    parkhaus_.getEinfahrtSensor().setFahrzeugErkannt(false);
    parkhaus_.getEinfahrtKamera().fahrzeugEntfernt();
    einfahrt_auf_schleife_.start(AUF_SCHLIESSSCHLEIFE_MS);
    einfahrt_schleife_frei_.start(SCHLIESSSCHLEIFE_FREI_MS);
    emit meldung(kennzeichen + " faehrt ins Parkhaus.", false);
    emit zustandGeaendert();
    return true;
}

void Parkbetrieb::einfahrtAufSchliessschleife()
{
    parkhaus_.getEinfahrtSchliessSensor().setFahrzeugErkannt(true);
    emit zustandGeaendert();
}

void Parkbetrieb::einfahrtSchliessen()
{
    einfahrt_auf_schleife_.stop();
    einfahrt_schleife_frei_.stop();
    parkhaus_.getEinfahrtSchliessSensor().setFahrzeugErkannt(false);
    parkhaus_.getVerwaltung().einfahrtAbschliessen();
    emit zustandGeaendert();
}

bool Parkbetrieb::einfahrtAbbrechen()
{
    const QString kennzeichen = getEinfahrtKennzeichen();
    if (kennzeichen.isEmpty()) {
        return fehler("Kein Fahrzeug an der Einfahrt.");
    }
    if (!fahrzeug(kennzeichen).qr_code.isEmpty()) {
        return fehler("Das Fahrzeug hat bereits ein Ticket und faehrt ein.");
    }

    fahrzeuge_.erase(kennzeichen);
    parkhaus_.getEinfahrtSensor().setFahrzeugErkannt(false);
    parkhaus_.getEinfahrtKamera().fahrzeugEntfernt();
    emit meldung(kennzeichen + " wendet und faehrt weg.", false);
    emit zustandGeaendert();
    return true;
}

bool Parkbetrieb::einparken(const QString& kennzeichen, int stellplatz)
{
    if (fahrzeuge_.count(kennzeichen) == 0 ||
        fahrzeug(kennzeichen).ort != FahrzeugOrt::Unterwegs) {
        return fehler(kennzeichen + " faehrt gerade nicht im Parkhaus.");
    }

    if (stellplatz < 1 ||
        stellplatz > parkhaus_.getAnzahlStellplaetze()) {
        return fehler(QString("Stellplatz %1 existiert nicht.").arg(stellplatz));
    }

    PraesenzSensor& sensor = parkhaus_.getPraesenzSensor(stellplatz);

    if (sensor.belegungErkennen()) {
        return fehler(QString("Auf Stellplatz %1 steht bereits ein Fahrzeug.")
                          .arg(stellplatz));
    }

    sensor.setIsPresent(true);

    Kamera& kamera = parkhaus_.getStellplatzKamera(stellplatz);
    kamera.fahrzeugErfassen(kennzeichen.toStdString());

    ParkErgebnis ergebnis = ParkErgebnis::Korrekt;

    try {
        ergebnis = parkhaus_.getVerwaltung().fahrzeugGeparkt(stellplatz, zeit_);
    }
    catch (const std::exception& ausnahme) {
        sensor.setIsPresent(false);
        kamera.fahrzeugEntfernt();
        return fehler(text(ausnahme.what()));
    }

    Fahrzeug& wagen = fahrzeug(kennzeichen);
    wagen.ort = FahrzeugOrt::Geparkt;
    wagen.stellplatz = stellplatz;

    if (ergebnis == ParkErgebnis::Korrekt) {
        emit meldung(
            QString("%1 steht korrekt auf Stellplatz %2.")
                .arg(kennzeichen).arg(stellplatz),
            false
            );
    }
    else {
        // Stop any previous warning sequence
        warnSoundTimer_.stop();

        // Start a new sequence of three beeps
        warnSoundCount_ = 0;

        warnSound_.play();
        ++warnSoundCount_;

        warnSoundTimer_.start();

        emit meldung(
            QString("ALARM: %1 steht auf Stellplatz %2, reserviert ist Stellplatz %3!")
                .arg(kennzeichen)
                .arg(stellplatz)
                .arg(wagen.ziel_stellplatz),
            true
            );
    }

    emit zustandGeaendert();
    return true;
}

bool Parkbetrieb::ausparken(const QString& kennzeichen)
{
    if (fahrzeuge_.count(kennzeichen) == 0 || fahrzeug(kennzeichen).ort != FahrzeugOrt::Geparkt) {
        return fehler(kennzeichen + " ist nicht geparkt.");
    }

    Fahrzeug& wagen = fahrzeug(kennzeichen);
    const int stellplatz = wagen.stellplatz;
    parkhaus_.getPraesenzSensor(stellplatz).setIsPresent(false);
    parkhaus_.getStellplatzKamera(stellplatz).fahrzeugEntfernt();

    try {
        parkhaus_.getVerwaltung().fahrzeugAusgeparkt(stellplatz);
    } catch (const std::exception& ausnahme) {
        return fehler(text(ausnahme.what()));
    }

    wagen.ort = FahrzeugOrt::Unterwegs;
    wagen.stellplatz = KEIN_STELLPLATZ;
    emit meldung(QString("%1 verlaesst Stellplatz %2.").arg(kennzeichen).arg(stellplatz), false);
    emit zustandGeaendert();
    return true;
}

bool Parkbetrieb::zurAusfahrtFahren(const QString& kennzeichen)
{
    if (fahrzeuge_.count(kennzeichen) == 0) {
        return fehler(kennzeichen + " ist nicht im Parkhaus.");
    }
    if (fahrzeug(kennzeichen).ort == FahrzeugOrt::Geparkt && !ausparken(kennzeichen)) {
        return false;
    }
    if (fahrzeug(kennzeichen).ort != FahrzeugOrt::Unterwegs) {
        return fehler(kennzeichen + " kann gerade nicht zur Ausfahrt fahren.");
    }

    fahrzeug(kennzeichen).ort = FahrzeugOrt::WartetAufAusfahrt;
    ausfahrt_warteschlange_.push_back(kennzeichen);
    emit meldung(kennzeichen + " faehrt zur Ausfahrt.", false);

    if (istAusfahrtFrei()) {
        anAusfahrtVorfahren();
    }

    emit zustandGeaendert();
    return true;
}

void Parkbetrieb::anAusfahrtVorfahren()
{
    if (!istAusfahrtFrei() || ausfahrt_warteschlange_.empty()) {
        return;
    }

    const QString kennzeichen = ausfahrt_warteschlange_.front();
    ausfahrt_warteschlange_.pop_front();
    fahrzeug(kennzeichen).ort = FahrzeugOrt::AnAusfahrt;
    parkhaus_.getAusfahrtSensor().setFahrzeugErkannt(true);
    parkhaus_.getAusfahrtKamera().fahrzeugErfassen(kennzeichen.toStdString());
    ausfahrt_display_ = "Bitte Ticket einstecken";
    emit meldung(kennzeichen + " steht an der Ausfahrt.", false);
    emit zustandGeaendert();
}

bool Parkbetrieb::ticketScannen()
{
    const QString kennzeichen = getAusfahrtKennzeichen();
    if (kennzeichen.isEmpty()) {
        return fehler("Kein Fahrzeug an der Ausfahrt.");
    }

    try {
        ParkhausVerwaltung& verwaltung = parkhaus_.getVerwaltung();
        const Ticket& ticket = verwaltung.getTicketVerwaltung().ticketZuQrCode(fahrzeug(kennzeichen).qr_code.toStdString());
        const double betrag = verwaltung.ausfahrtTicketPruefen(ticket, zeit_);
        const auto minuten = std::chrono::duration_cast<std::chrono::minutes>(zeit_ - ticket.getErstellungsZeit()).count();

        ausfahrt_display_ = QString("Einfahrt: %1\nParkdauer: %2 h %3 min\nZu zahlen: %4")
                                .arg(text(zeitText(ticket.getErstellungsZeit())))
                                .arg(minuten / 60).arg(minuten % 60).arg(euro(betrag));
    } catch (const std::exception& ausnahme) {
        ausfahrt_display_ = text(ausnahme.what());
        return fehler(ausfahrt_display_);
    }

    emit zustandGeaendert();
    return true;
}

bool Parkbetrieb::bezahlen(Zahlungsmethode methode, const Karte& karte)
{
    ParkhausVerwaltung& verwaltung = parkhaus_.getVerwaltung();
    if (!verwaltung.hatOffeneAusfahrt()) {
        return fehler("Bitte zuerst das Ticket scannen.");
    }

    const double betrag = verwaltung.getAusfahrtBetrag();
    const ZahlungsErgebnis ergebnis = verwaltung.ausfahrtBezahlen(methode, karte);
    ausfahrt_display_ = euro(betrag) + "\n"
                        + text(parkhaus_.getBezahlautomat().zahlungsbestaetigungSchicken(ergebnis));

    emit meldung(getAusfahrtKennzeichen() + ": " + text(Zahlung::ergebnisText(ergebnis)),
                 ergebnis != ZahlungsErgebnis::Erfolgreich);
    emit zustandGeaendert();
    return ergebnis == ZahlungsErgebnis::Erfolgreich;
}

bool Parkbetrieb::ausfahrtDurchfahren()
{
    const QString kennzeichen = getAusfahrtKennzeichen();
    if (kennzeichen.isEmpty()) {
        return fehler("Kein Fahrzeug an der Ausfahrt.");
    }
    if (!parkhaus_.getAusfahrtSchranke().istOffen()) {
        return fehler("Die Ausfahrtsschranke ist geschlossen - bitte zuerst bezahlen.");
    }

    fahrzeuge_.erase(kennzeichen);
    parkhaus_.getAusfahrtSensor().setFahrzeugErkannt(false);
    parkhaus_.getAusfahrtKamera().fahrzeugEntfernt();
    ausfahrt_auf_schleife_.start(AUF_SCHLIESSSCHLEIFE_MS);
    ausfahrt_schleife_frei_.start(SCHLIESSSCHLEIFE_FREI_MS);
    emit meldung(kennzeichen + " hat das Parkhaus verlassen.", false);
    emit zustandGeaendert();
    return true;
}

void Parkbetrieb::ausfahrtAufSchliessschleife()
{
    parkhaus_.getAusfahrtSchliessSensor().setFahrzeugErkannt(true);
    emit zustandGeaendert();
}

void Parkbetrieb::ausfahrtSchliessen()
{
    ausfahrt_auf_schleife_.stop();
    ausfahrt_schleife_frei_.stop();
    parkhaus_.getAusfahrtSchliessSensor().setFahrzeugErkannt(false);
    parkhaus_.getVerwaltung().ausfahrtAbschliessen();
    ausfahrt_display_ = "Willkommen";
    emit zustandGeaendert();
    anAusfahrtVorfahren();
}

void Parkbetrieb::bestandEinlesen()
{
    for (int stellplatz : bestandsStellplaetze()) {
        const auto vorher = std::chrono::minutes(zufallsZahl(MIN_BESTAND_MINUTEN, MAX_BESTAND_MINUTEN));
        if (!fahrzeugEinfahrenLassen(zufaelligesKennzeichen(), zeit_ - vorher, stellplatz)) {
            break;
        }
    }

    letzter_ticket_text_.clear();
    emit zustandGeaendert();
}

std::vector<int> Parkbetrieb::bestandsStellplaetze()
{
    const int je_ebene = RoutenPlanung::getAnzahlStellplaetze() / RoutenPlanung::getAnzahlEbenen();
    std::vector<int> ausgewaehlt;

    for (int ebene = 0; ebene < RoutenPlanung::getAnzahlEbenen(); ++ebene) {
        std::vector<int> plaetze;
        for (int platz = 1; platz <= je_ebene; ++platz) {
            plaetze.push_back(ebene * je_ebene + platz);
        }

        std::shuffle(plaetze.begin(), plaetze.end(), zufall_);
        const int anzahl = zufallsZahl(MIN_BESTAND_JE_EBENE, MAX_BESTAND_JE_EBENE);
        ausgewaehlt.insert(ausgewaehlt.end(), plaetze.begin(), plaetze.begin() + anzahl);
    }

    return ausgewaehlt;
}

bool Parkbetrieb::fahrzeugEinfahrenLassen(const QString& kennzeichen, Zeitpunkt einfahrt, int stellplatz)
{
    if (!fahrzeugKommtAnEinfahrt(kennzeichen)) {
        return false;
    }

    try {
        const Ticket& ticket = parkhaus_.getVerwaltung().einfahrtAnfordern(einfahrt, stellplatz);
        Fahrzeug& wagen = fahrzeug(kennzeichen);
        wagen.qr_code = text(ticket.getQrCode());
        wagen.ziel_stellplatz = std::stoi(ticket.getZugewiesenerStellplatz());
    } catch (const std::exception& ausnahme) {
        einfahrtAbbrechen();
        return fehler(text(ausnahme.what()));
    }

    if (!einfahrtDurchfahren()) {
        return false;
    }

    einfahrtSchliessen();
    return einparken(kennzeichen, fahrzeug(kennzeichen).ziel_stellplatz);
}

void Parkbetrieb::uhrWeiterstellen()
{
    zeit_ += std::chrono::minutes(UHR_TEMPO_MINUTEN);
    emit zustandGeaendert();
}

int Parkbetrieb::zufallsZahl(int von, int bis)
{
    return std::uniform_int_distribution<int>(von, bis)(zufall_);
}

QString Parkbetrieb::zufaelligesKennzeichen()
{
    QString kennzeichen;
    do {
        kennzeichen = zufallsZahl(1, PROZENT) <= AUSLAND_PROZENT
                          ? auslaendischesKennzeichen()
                          : deutschesKennzeichen();
    } while (fahrzeuge_.count(kennzeichen) > 0);

    return kennzeichen;
}

QString Parkbetrieb::zufallsBuchstaben(int anzahl)
{
    QString buchstaben;
    for (int stelle = 0; stelle < anzahl; ++stelle) {
        buchstaben += QChar('A' + zufallsZahl(0, 25));
    }
    return buchstaben;
}

QString Parkbetrieb::deutschesKennzeichen()
{
    const std::string& ort = ORTSKENNUNGEN[
        static_cast<std::size_t>(zufallsZahl(0, static_cast<int>(ORTSKENNUNGEN.size()) - 1))
    ];

    QString kennzeichen = QString("%1-%2 %3")
                              .arg(text(ort), zufallsBuchstaben(zufallsZahl(1, 2)))
                              .arg(zufallsZahl(1, MAX_KENNZEICHEN_ZAHL));

    if (zufallsZahl(1, PROZENT) <= E_KENNZEICHEN_PROZENT) {
        kennzeichen += "E";
    }

    return kennzeichen;
}

QString Parkbetrieb::auslaendischesKennzeichen()
{
    switch (zufallsZahl(0, 2)) {
    case 0:
        return QString("%1-%2-%3").arg(zufallsBuchstaben(2)).arg(zufallsZahl(100, 999)).arg(zufallsBuchstaben(2));
    case 1:
        return QString("%1 %2").arg(zufallsBuchstaben(2)).arg(zufallsZahl(10000, 99999));
    default:
        return QString("%1-%2-%3").arg(zufallsZahl(10, 99)).arg(zufallsBuchstaben(3)).arg(zufallsZahl(1, 9));
    }
}
