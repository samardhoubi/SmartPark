#include <QtTest>

#include "QRScanner.h"
#include "Ticket.h"
#include "TicketVerwaltung.h"
#include "parkhausverwaltung.h"
#include "praesenzsensor.h"

#include <memory>
#include <string>

// Komponententest der Klasse QRScanner.
// Der Test uebernimmt die Rolle des PraesenzSensors (Stub) und meldet die Belegung
// direkt ueber belegungEmpfangen() - so wird nur der QRScanner getestet.
//
// White-Box: Entscheidungsueberdeckung fuer bestaetigung()
// Die Methode hat drei Entscheidungen:
//   E1: if (!status_)                                      Scanner aus?
//   E2: if (belegung leer || ticket-stellplatz leer)       Daten fehlen?
//   E3: if (belegter_stellplatz_ != ticket_stellplatz_)    falscher Platz?
//
//   Testfall | E1 | E2 | E3 | Erwartung
//   TF1      | T  | -  | -  | false
//   TF2      | F  | T  | -  | false (keine Belegung gemeldet)
//   TF3      | F  | T  | -  | false (kein Ticket gescannt)
//   TF4      | F  | F  | T  | false, LED rot
//   TF5      | F  | F  | F  | true,  LED gruen
// -> jede Entscheidung einmal true und einmal false: 100 % Entscheidungsueberdeckung
//
// Black-Box (anwendungsfallbasiert): UC #6 QR-Code scannen, UC #7 Stellplatz bestaetigen
class TstQRScanner : public QObject
{
    Q_OBJECT

private slots:
    void init();
    void cleanup();

    // Anfangszustand
    void konstruktor_neuerScanner_bereitUndLedGruen();
    void belegungEmpfangen_fahrzeugSteht_ledGelb();

    // QRCodeScan()
    void qrCodeScan_gueltigesTicket_true();
    void qrCodeScan_scannerAus_false();
    void qrCodeScan_ticketOhneQrCode_falseUndLedRot();
    void qrCodeScan_verwendetesTicket_falseUndLedRot();

    // bestaetigung() - Entscheidungsueberdeckung TF1..TF5
    void bestaetigung_TF1_scannerAus_false();
    void bestaetigung_TF2_keineBelegung_false();
    void bestaetigung_TF3_keinTicketGescannt_false();
    void bestaetigung_TF4_falscherStellplatz_falseUndLedRot();
    void bestaetigung_TF5_richtigerStellplatz_trueUndLedGruen();

    // Alternativablauf aus dem Sequenzdiagramm: Fahrer parkt um und bestaetigt erneut
    void bestaetigung_nachUmparken_true();

private:
    PraesenzSensor sensor_;  // nur fuer die UML-Assoziation im Konstruktor
    std::unique_ptr<ParkhausVerwaltung> parkhaus_;
    std::unique_ptr<TicketVerwaltung> verwaltung_;  // liefert vollstaendige Testtickets
    std::unique_ptr<QRScanner> scanner_;

    const Ticket& ticketFuerStellplatz(const std::string& stellplatz);
};

void TstQRScanner::init()
{
    parkhaus_ = std::make_unique<ParkhausVerwaltung>();
    verwaltung_ = std::make_unique<TicketVerwaltung>(*parkhaus_);
    scanner_ = std::make_unique<QRScanner>(*parkhaus_, sensor_);
}

void TstQRScanner::cleanup()
{
    scanner_.reset();
    verwaltung_.reset();
    parkhaus_.reset();
}

const Ticket& TstQRScanner::ticketFuerStellplatz(const std::string& stellplatz)
{
    verwaltung_->setZielPunkt(stellplatz);
    return verwaltung_->TicketErstellen();
}

void TstQRScanner::konstruktor_neuerScanner_bereitUndLedGruen()
{
    QVERIFY(scanner_->getStatus());
    QCOMPARE(scanner_->getLEDFarbe(), LEDFarbe::Gruen);
}

void TstQRScanner::belegungEmpfangen_fahrzeugSteht_ledGelb()
{
    scanner_->belegungEmpfangen("3");

    QCOMPARE(scanner_->getLEDFarbe(), LEDFarbe::Gelb);
}

void TstQRScanner::qrCodeScan_gueltigesTicket_true()
{
    QVERIFY(scanner_->QRCodeScan(ticketFuerStellplatz("3")));
}

void TstQRScanner::qrCodeScan_scannerAus_false()
{
    scanner_->setStatus(false);

    QTest::ignoreMessage(QtWarningMsg, "QR-Scanner ist nicht verfuegbar.");
    QVERIFY(!scanner_->QRCodeScan(ticketFuerStellplatz("3")));
}

void TstQRScanner::qrCodeScan_ticketOhneQrCode_falseUndLedRot()
{
    const Ticket ticket_ohne_qr_code("3");

    QTest::ignoreMessage(QtWarningMsg, "QR-Code ungueltig oder Ticket bereits verwendet.");
    QVERIFY(!scanner_->QRCodeScan(ticket_ohne_qr_code));
    QCOMPARE(scanner_->getLEDFarbe(), LEDFarbe::Rot);
}

void TstQRScanner::qrCodeScan_verwendetesTicket_falseUndLedRot()
{
    const Ticket& ticket = ticketFuerStellplatz("3");
    verwaltung_->ticketEntwerten(ticket.getQrCode());

    QTest::ignoreMessage(QtWarningMsg, "QR-Code ungueltig oder Ticket bereits verwendet.");
    QVERIFY(!scanner_->QRCodeScan(ticket));
    QCOMPARE(scanner_->getLEDFarbe(), LEDFarbe::Rot);
}

void TstQRScanner::bestaetigung_TF1_scannerAus_false()
{
    scanner_->belegungEmpfangen("3");
    scanner_->QRCodeScan(ticketFuerStellplatz("3"));
    scanner_->setStatus(false);

    QTest::ignoreMessage(QtWarningMsg, "QR-Scanner ist nicht verfuegbar.");
    QVERIFY(!scanner_->bestaetigung());
}

void TstQRScanner::bestaetigung_TF2_keineBelegung_false()
{
    QVERIFY(scanner_->QRCodeScan(ticketFuerStellplatz("3")));

    QTest::ignoreMessage(QtWarningMsg, "Bestaetigung nicht moeglich: Belegung oder Ticket fehlt.");
    QVERIFY(!scanner_->bestaetigung());
}

void TstQRScanner::bestaetigung_TF3_keinTicketGescannt_false()
{
    scanner_->belegungEmpfangen("3");

    QTest::ignoreMessage(QtWarningMsg, "Bestaetigung nicht moeglich: Belegung oder Ticket fehlt.");
    QVERIFY(!scanner_->bestaetigung());
    QCOMPARE(scanner_->getLEDFarbe(), LEDFarbe::Gelb);
}

void TstQRScanner::bestaetigung_TF4_falscherStellplatz_falseUndLedRot()
{
    scanner_->belegungEmpfangen("4");
    QVERIFY(scanner_->QRCodeScan(ticketFuerStellplatz("3")));

    QTest::ignoreMessage(QtWarningMsg, "Falscher Stellplatz: belegt 4, zugewiesen 3.");
    QVERIFY(!scanner_->bestaetigung());
    QCOMPARE(scanner_->getLEDFarbe(), LEDFarbe::Rot);
}

void TstQRScanner::bestaetigung_TF5_richtigerStellplatz_trueUndLedGruen()
{
    scanner_->belegungEmpfangen("3");
    QVERIFY(scanner_->QRCodeScan(ticketFuerStellplatz("3")));

    QVERIFY(scanner_->bestaetigung());
    QCOMPARE(scanner_->getLEDFarbe(), LEDFarbe::Gruen);
}

void TstQRScanner::bestaetigung_nachUmparken_true()
{
    scanner_->belegungEmpfangen("4");
    QVERIFY(scanner_->QRCodeScan(ticketFuerStellplatz("3")));
    QTest::ignoreMessage(QtWarningMsg, "Falscher Stellplatz: belegt 4, zugewiesen 3.");
    QVERIFY(!scanner_->bestaetigung());

    scanner_->belegungEmpfangen("3");

    QVERIFY(scanner_->bestaetigung());
    QCOMPARE(scanner_->getLEDFarbe(), LEDFarbe::Gruen);
}

QTEST_APPLESS_MAIN(TstQRScanner)
#include "tst_qrscanner.moc"