#include <QtTest>

#include "QRScanner.h"
#include "Ticket.h"
#include "TicketVerwaltung.h"

#include <memory>
#include <string>

// Komponententest der Klasse QRScanner (am Bezahlautomaten der Ausfahrt).
//
// White-Box: Entscheidungsueberdeckung fuer bestaetigung()
//   E1: if (!status_)                     Scanner aus?
//   E2: if (gelesener_qr_code_ leer)      nichts gescannt?
//   E3: gueltig ? Gruen : Rot             Ticket gueltig?
//
//   Testfall | E1 | E2 | E3 | Erwartung
//   TF1      | T  | -  | -  | false
//   TF2      | F  | T  | -  | false
//   TF3      | F  | F  | F  | false, LED rot   (Ticket bereits bezahlt)
//   TF4      | F  | F  | T  | true,  LED gruen
// -> jede Entscheidung einmal true und einmal false: 100 % Entscheidungsueberdeckung
class TstQRScanner : public QObject
{
    Q_OBJECT

private slots:
    void init();
    void cleanup();


    void qrCodeScan_gueltigesTicket_trueUndLedGelb();

    void bestaetigung_TF1_scannerAus_false();
    void bestaetigung_TF2_nichtsGescannt_false();
    void bestaetigung_TF3_bezahltesTicket_falseUndLedRot();
    void bestaetigung_TF4_gueltigesTicket_trueUndLedGruen();

private:
    std::unique_ptr<TicketVerwaltung> verwaltung_;
    std::unique_ptr<QRScanner> scanner_;

    const Ticket& testTicket();
};

void TstQRScanner::init()
{
    verwaltung_ = std::make_unique<TicketVerwaltung>();
    scanner_ = std::make_unique<QRScanner>(*verwaltung_);
}

void TstQRScanner::cleanup()
{
    scanner_.reset();
    verwaltung_.reset();
}

const Ticket& TstQRScanner::testTicket()
{
    verwaltung_->setZielPunkt("3");
    return verwaltung_->TicketErstellen("B-AB 1234");
}

void TstQRScanner::qrCodeScan_gueltigesTicket_trueUndLedGelb()
{
    QVERIFY(scanner_->QRCodeScan(testTicket()));

    QCOMPARE(scanner_->getGelesenerQrCode(), std::string("SP-000001"));
    QCOMPARE(scanner_->getLEDFarbe(), LEDFarbe::Gelb);
}

void TstQRScanner::bestaetigung_TF1_scannerAus_false()
{
    scanner_->QRCodeScan(testTicket());
    scanner_->setStatus(false);

    QTest::ignoreMessage(QtWarningMsg, "QR-Scanner ist nicht verfuegbar.");
    QVERIFY(!scanner_->bestaetigung());
}

void TstQRScanner::bestaetigung_TF2_nichtsGescannt_false()
{
    QTest::ignoreMessage(QtWarningMsg, "Bestaetigung nicht moeglich: kein QR-Code gelesen.");
    QVERIFY(!scanner_->bestaetigung());
}

void TstQRScanner::bestaetigung_TF3_bezahltesTicket_falseUndLedRot()
{
    const Ticket& ticket = testTicket();
    verwaltung_->ticketEntwerten(ticket.getQrCode());
    scanner_->QRCodeScan(ticket);

    QVERIFY(!scanner_->bestaetigung());
    QCOMPARE(scanner_->getLEDFarbe(), LEDFarbe::Rot);
}

void TstQRScanner::bestaetigung_TF4_gueltigesTicket_trueUndLedGruen()
{
    scanner_->QRCodeScan(testTicket());

    QVERIFY(scanner_->bestaetigung());
    QCOMPARE(scanner_->getLEDFarbe(), LEDFarbe::Gruen);
}

QTEST_APPLESS_MAIN(TstQRScanner)
#include "tst_qrscanner.moc"
