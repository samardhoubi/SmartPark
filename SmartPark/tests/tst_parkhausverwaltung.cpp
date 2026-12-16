#include <QtTest>

#include "parkhaus.h"

#include <chrono>
#include <memory>
#include <stdexcept>
#include <string>

// Integrationstest: ParkhausVerwaltung mit der Hardware des Parkhauses.
// Der Test spielt die "echte Welt": er stellt Fahrzeuge vor Sensoren und Kameras
// und prueft, wie die Steuerung reagiert (LEDs, Alarm, Schranken, Berichte, Zahlung).
//
// Hauptablauf 11.1: nach jeder Stellplatzvergabe erhaelt der HUB ueber updateState() den neuen
// Zustand; zustandsuebersicht() fasst den Zustand des Parkhauses zusammen.
//
// Anwendungsfallbasiert:
//   Einfahrt (UC #1-#5): Erfolg, Kennzeichen nicht lesbar, Fahrzeug schon im Parkhaus,
//                        Parkhaus voll
//   Parken:              eigener Stellplatz, fremder Stellplatz (Alarm), Umparken
//   Ausfahrt (UC #8-#9): Gebuehr, abgelehnte Zahlung, erfolgreiche Zahlung, bezahltes
//                        Ticket erneut, Ticket eines anderen Fahrzeugs
//
// White-Box: Entscheidungsueberdeckung fuer einfahrtAbschliessen()
//   E1: Schleife vor der Schranke belegt?   E2: Schleife hinter der Schranke belegt?
//
//   Testfall | E1 | E2 | Erwartung
//   TF1      | F  | F  | Schranke schliesst (true)
//   TF2      | T  | -  | Schranke bleibt offen (false) - Fahrzeug noch davor
//   TF3      | F  | T  | Schranke bleibt offen (false) - Fahrzeug faehrt gerade durch
class TstParkhausVerwaltung : public QObject
{
    Q_OBJECT

private slots:
    void init();
    void cleanup();


    void einfahrt_lesbaresKennzeichen_ticketLedGruenSchrankeOffen();
    void einfahrt_kennzeichenNichtLesbar_wirftExceptionUndBericht();
    void einfahrt_fahrzeugBereitsImParkhaus_wirftException();
    void einfahrt_parkhausVoll_wirftException();
    void updateState_nachEinfahrt_hubZeigtEinenPlatzWeniger();
    void zustandsuebersicht_neuesParkhaus_alleFreiSchrankenZu();
    void einfahrtAbschliessen_TF1_beideSchleifenFrei_schrankeGeschlossen();
    void einfahrtAbschliessen_TF2_fahrzeugVorSchranke_bleibtOffen();
    void einfahrtAbschliessen_TF3_fahrzeugAufSchliessschleife_bleibtOffen();

    void parken_eigenerStellplatz_korrektLedRotOhneAlarm();
    void parken_fremderStellplatz_alarmUndBericht();
    void ausparken_nachFalschparken_alarmAusUndLedAus();

    void ausfahrt_gueltigesTicket_gebuehrNachParkdauer();
    void ausfahrt_ungueltigeKarte_abgelehntUndSchrankeZu();
    void ausfahrt_gueltigeKarteNachAblehnung_schrankeOffenTicketVerwendet();
    void ausfahrt_bereitsBezahltesTicket_wirftException();
    void ausfahrt_ticketEinesAnderenFahrzeugs_wirftException();

private:
    using Zeitpunkt = std::chrono::system_clock::time_point;

    std::unique_ptr<Parkhaus> parkhaus_;
    Zeitpunkt einfahrt_zeit_;

    ParkhausVerwaltung& verwaltung() { return parkhaus_->getVerwaltung(); }
    const Ticket& einfahren(const std::string& kennzeichen);
    ParkErgebnis parken(int stellplatz, const std::string& kennzeichen);
    void ausparken(int stellplatz);
    void anAusfahrtVorfahren(const std::string& kennzeichen);

    static const Karte GUELTIGE_KARTE;
    static const Karte ABGELAUFENE_KARTE;
};

const Karte TstParkhausVerwaltung::GUELTIGE_KARTE = {"5555 5555 5555 4444", 12, 2099, 500.0};
const Karte TstParkhausVerwaltung::ABGELAUFENE_KARTE = {"4111 1111 1111 1111", 1, 2020, 500.0};

void TstParkhausVerwaltung::init()
{
    parkhaus_ = std::make_unique<Parkhaus>("SmartPark", "Teststrasse 1");
    einfahrt_zeit_ = std::chrono::system_clock::now() - std::chrono::hours(3) - std::chrono::minutes(10);
}

void TstParkhausVerwaltung::cleanup()
{
    parkhaus_.reset();
}

const Ticket& TstParkhausVerwaltung::einfahren(const std::string& kennzeichen)
{
    parkhaus_->getEinfahrtSensor().setFahrzeugErkannt(true);
    parkhaus_->getEinfahrtKamera().fahrzeugErfassen(kennzeichen);
    const Ticket& ticket = verwaltung().einfahrtAnfordern(einfahrt_zeit_);
    parkhaus_->getEinfahrtSensor().setFahrzeugErkannt(false);
    parkhaus_->getEinfahrtKamera().fahrzeugEntfernt();
    verwaltung().einfahrtAbschliessen();
    return ticket;
}

ParkErgebnis TstParkhausVerwaltung::parken(int stellplatz, const std::string& kennzeichen)
{
    parkhaus_->getPraesenzSensor(stellplatz).setIsPresent(true);
    parkhaus_->getStellplatzKamera(stellplatz).fahrzeugErfassen(kennzeichen);
    return verwaltung().fahrzeugGeparkt(stellplatz, einfahrt_zeit_);
}

void TstParkhausVerwaltung::ausparken(int stellplatz)
{
    parkhaus_->getPraesenzSensor(stellplatz).setIsPresent(false);
    parkhaus_->getStellplatzKamera(stellplatz).fahrzeugEntfernt();
    verwaltung().fahrzeugAusgeparkt(stellplatz);
}

void TstParkhausVerwaltung::anAusfahrtVorfahren(const std::string& kennzeichen)
{
    parkhaus_->getAusfahrtSensor().setFahrzeugErkannt(true);
    parkhaus_->getAusfahrtKamera().fahrzeugErfassen(kennzeichen);
}

void TstParkhausVerwaltung::einfahrt_lesbaresKennzeichen_ticketLedGruenSchrankeOffen()
{
    parkhaus_->getEinfahrtSensor().setFahrzeugErkannt(true);
    parkhaus_->getEinfahrtKamera().fahrzeugErfassen("B-AB 1234");

    const Ticket& ticket = verwaltung().einfahrtAnfordern(einfahrt_zeit_);

    QCOMPARE(ticket.getKennzeichen(), std::string("B-AB 1234"));
    QCOMPARE(ticket.getZugewiesenerStellplatz(), std::string("1"));
    QCOMPARE(parkhaus_->getPraesenzSensor(1).getLEDFarbe(), LEDFarbe::Gruen);
    QVERIFY(parkhaus_->getEinfahrtSchranke().istOffen());
    QCOMPARE(verwaltung().getAnzahlFreiePlaetze(), 47);
    QCOMPARE(verwaltung().getHub().getAnzeigeText(), std::string("FREI 47"));
}

void TstParkhausVerwaltung::einfahrt_kennzeichenNichtLesbar_wirftExceptionUndBericht()
{
    parkhaus_->getEinfahrtSensor().setFahrzeugErkannt(true);
    parkhaus_->getEinfahrtKamera().fahrzeugErfassen("???");

    QVERIFY_THROWS_EXCEPTION(std::runtime_error, verwaltung().einfahrtAnfordern(einfahrt_zeit_));
    QCOMPARE(verwaltung().getBerichtVerwaltung().getBerichte().size(), std::size_t(1));
    QVERIFY(!parkhaus_->getEinfahrtSchranke().istOffen());
}

void TstParkhausVerwaltung::einfahrt_fahrzeugBereitsImParkhaus_wirftException()
{
    einfahren("B-AB 1234");
    parkhaus_->getEinfahrtSensor().setFahrzeugErkannt(true);
    parkhaus_->getEinfahrtKamera().fahrzeugErfassen("B-AB 1234");

    QVERIFY_THROWS_EXCEPTION(std::runtime_error, verwaltung().einfahrtAnfordern(einfahrt_zeit_));
    QCOMPARE(verwaltung().getAnzahlFreiePlaetze(), 47);
}

void TstParkhausVerwaltung::einfahrt_parkhausVoll_wirftException()
{
    for (int nummer = 1; nummer <= 48; ++nummer) {
        einfahren("M-X " + std::to_string(nummer));
    }
    parkhaus_->getEinfahrtSensor().setFahrzeugErkannt(true);
    parkhaus_->getEinfahrtKamera().fahrzeugErfassen("M-X 99");

    QTest::ignoreMessage(QtWarningMsg, "Warnung: Keine freien Stellplaetze.");
    QVERIFY_THROWS_EXCEPTION(std::runtime_error, verwaltung().einfahrtAnfordern(einfahrt_zeit_));
    QCOMPARE(verwaltung().getHub().getAnzeigeText(), std::string("BESETZT"));
}

void TstParkhausVerwaltung::einfahrtAbschliessen_TF1_beideSchleifenFrei_schrankeGeschlossen()
{
    einfahren("B-AB 1234");

    QVERIFY(!parkhaus_->getEinfahrtSchranke().istOffen());
}

void TstParkhausVerwaltung::einfahrtAbschliessen_TF2_fahrzeugVorSchranke_bleibtOffen()
{
    parkhaus_->getEinfahrtSensor().setFahrzeugErkannt(true);
    parkhaus_->getEinfahrtKamera().fahrzeugErfassen("B-AB 1234");
    verwaltung().einfahrtAnfordern(einfahrt_zeit_);

    QVERIFY(!verwaltung().einfahrtAbschliessen());
    QVERIFY(parkhaus_->getEinfahrtSchranke().istOffen());
}

void TstParkhausVerwaltung::einfahrtAbschliessen_TF3_fahrzeugAufSchliessschleife_bleibtOffen()
{
    parkhaus_->getEinfahrtSensor().setFahrzeugErkannt(true);
    parkhaus_->getEinfahrtKamera().fahrzeugErfassen("B-AB 1234");
    verwaltung().einfahrtAnfordern(einfahrt_zeit_);
    parkhaus_->getEinfahrtSensor().setFahrzeugErkannt(false);
    parkhaus_->getEinfahrtSchliessSensor().setFahrzeugErkannt(true);

    QVERIFY(!verwaltung().einfahrtAbschliessen());
    QVERIFY(parkhaus_->getEinfahrtSchranke().istOffen());

    parkhaus_->getEinfahrtSchliessSensor().setFahrzeugErkannt(false);
    QVERIFY(verwaltung().einfahrtAbschliessen());
    QVERIFY(!parkhaus_->getEinfahrtSchranke().istOffen());
}

void TstParkhausVerwaltung::parken_eigenerStellplatz_korrektLedRotOhneAlarm()
{
    einfahren("B-AB 1234");

    QCOMPARE(parken(1, "B-AB 1234"), ParkErgebnis::Korrekt);
    QCOMPARE(parkhaus_->getPraesenzSensor(1).getLEDFarbe(), LEDFarbe::Rot);
    QVERIFY(!parkhaus_->getPraesenzSensor(1).istAlarmAktiv());
    QVERIFY(verwaltung().getBerichtVerwaltung().getBerichte().empty());
}

void TstParkhausVerwaltung::parken_fremderStellplatz_alarmUndBericht()
{
    einfahren("B-AB 1234");

    QTest::ignoreMessage(QtWarningMsg, "Stellplatz 5: Alarm - Fahrzeug steht auf einem fremden Stellplatz.");
    QCOMPARE(parken(5, "B-AB 1234"), ParkErgebnis::FalscherStellplatz);

    QVERIFY(parkhaus_->getPraesenzSensor(5).istAlarmAktiv());
    QCOMPARE(parkhaus_->getPraesenzSensor(5).getLEDFarbe(), LEDFarbe::Rot);
    QCOMPARE(parkhaus_->getPraesenzSensor(1).getLEDFarbe(), LEDFarbe::Gruen);
    QCOMPARE(verwaltung().getBerichtVerwaltung().getBerichte().back().getFehlerTyp(), std::string("Falschparker"));
    QCOMPARE(verwaltung().getAnzahlFreiePlaetze(), 46);
}

void TstParkhausVerwaltung::ausparken_nachFalschparken_alarmAusUndLedAus()
{
    einfahren("B-AB 1234");
    QTest::ignoreMessage(QtWarningMsg, "Stellplatz 5: Alarm - Fahrzeug steht auf einem fremden Stellplatz.");
    parken(5, "B-AB 1234");

    ausparken(5);

    QVERIFY(!parkhaus_->getPraesenzSensor(5).istAlarmAktiv());
    QCOMPARE(parkhaus_->getPraesenzSensor(5).getLEDFarbe(), LEDFarbe::Aus);
    QCOMPARE(parken(1, "B-AB 1234"), ParkErgebnis::Korrekt);
}

// Parkdauer 3 h 10 min = 4 angefangene Stunden = 8,00 EUR
void TstParkhausVerwaltung::ausfahrt_gueltigesTicket_gebuehrNachParkdauer()
{
    const Ticket& ticket = einfahren("B-AB 1234");
    anAusfahrtVorfahren("B-AB 1234");

    QCOMPARE(verwaltung().ausfahrtTicketPruefen(ticket, std::chrono::system_clock::now()), 8.0);
    QCOMPARE(parkhaus_->getQRScanner().getLEDFarbe(), LEDFarbe::Gruen);
}

void TstParkhausVerwaltung::ausfahrt_ungueltigeKarte_abgelehntUndSchrankeZu()
{
    const Ticket& ticket = einfahren("B-AB 1234");
    anAusfahrtVorfahren("B-AB 1234");
    verwaltung().ausfahrtTicketPruefen(ticket, std::chrono::system_clock::now());

    QTest::ignoreMessage(QtWarningMsg, "Zahlung abgelehnt: Karte ungueltig.");
    QCOMPARE(verwaltung().ausfahrtBezahlen(Zahlungsmethode::Kreditkarte, ABGELAUFENE_KARTE),
             ZahlungsErgebnis::KarteUngueltig);

    QVERIFY(!parkhaus_->getAusfahrtSchranke().istOffen());
    QVERIFY(verwaltung().hatOffeneAusfahrt());
    QCOMPARE(verwaltung().getBerichtVerwaltung().getBerichte().back().getFehlerTyp(),
             std::string("Zahlung abgelehnt"));
}

void TstParkhausVerwaltung::ausfahrt_gueltigeKarteNachAblehnung_schrankeOffenTicketVerwendet()
{
    const Ticket& ticket = einfahren("B-AB 1234");
    anAusfahrtVorfahren("B-AB 1234");
    verwaltung().ausfahrtTicketPruefen(ticket, std::chrono::system_clock::now());
    QTest::ignoreMessage(QtWarningMsg, "Zahlung abgelehnt: Karte ungueltig.");
    verwaltung().ausfahrtBezahlen(Zahlungsmethode::Kreditkarte, ABGELAUFENE_KARTE);

    QCOMPARE(verwaltung().ausfahrtBezahlen(Zahlungsmethode::NFC, GUELTIGE_KARTE), ZahlungsErgebnis::Erfolgreich);

    QVERIFY(parkhaus_->getAusfahrtSchranke().istOffen());
    QCOMPARE(ticket.getStatus(), TicketStatus::Verwendet);
    QCOMPARE(verwaltung().getZahlungsVerwaltung().getUmsatz(), 8.0);
}

void TstParkhausVerwaltung::ausfahrt_bereitsBezahltesTicket_wirftException()
{
    const Ticket& ticket = einfahren("B-AB 1234");
    anAusfahrtVorfahren("B-AB 1234");
    verwaltung().ausfahrtTicketPruefen(ticket, std::chrono::system_clock::now());
    verwaltung().ausfahrtBezahlen(Zahlungsmethode::NFC, GUELTIGE_KARTE);
    parkhaus_->getAusfahrtSensor().setFahrzeugErkannt(false);
    QVERIFY(verwaltung().ausfahrtAbschliessen());
    parkhaus_->getAusfahrtSensor().setFahrzeugErkannt(true);

    QVERIFY_THROWS_EXCEPTION(std::runtime_error,
                             verwaltung().ausfahrtTicketPruefen(ticket, std::chrono::system_clock::now()));
    QCOMPARE(parkhaus_->getQRScanner().getLEDFarbe(), LEDFarbe::Rot);
}

void TstParkhausVerwaltung::ausfahrt_ticketEinesAnderenFahrzeugs_wirftException()
{
    const Ticket& ticket = einfahren("B-AB 1234");
    einfahren("HH-X 7");
    anAusfahrtVorfahren("HH-X 7");

    QVERIFY_THROWS_EXCEPTION(std::runtime_error,
                             verwaltung().ausfahrtTicketPruefen(ticket, std::chrono::system_clock::now()));
}

void TstParkhausVerwaltung::updateState_nachEinfahrt_hubZeigtEinenPlatzWeniger()
{
    QCOMPARE(verwaltung().getHub().getAnzeigeText(), std::string("FREI 48"));

    einfahren("B-AB 1234");

    QCOMPARE(verwaltung().getHub().getAnzeigeText(), std::string("FREI 47"));
}

void TstParkhausVerwaltung::zustandsuebersicht_neuesParkhaus_alleFreiSchrankenZu()
{
    QCOMPARE(parkhaus_->zustandsuebersicht(),
             std::string("Parkhaus SmartPark, Teststrasse 1\n"
                         "Ebenen: 3, Stellplaetze: 48, frei: 48\n"
                         "Schranken: Einfahrt zu, Ausfahrt zu"));
}

QTEST_APPLESS_MAIN(TstParkhausVerwaltung)
#include "tst_parkhausverwaltung.moc"
