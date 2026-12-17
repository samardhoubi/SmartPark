#include <QtTest>

#include "Ticket.h"
#include "TicketAutomat.h"
#include "TicketVerwaltung.h"
#include "schranke.h"

#include <memory>
#include <string>

// Komponententest der Klasse TicketAutomat.
// Black-Box (anwendungsfallbasiert): UC #3 Ticket drucken und ausgeben.
//   Erfolgsfall: Automat bereit         -> Ticket gedruckt, Schranke geoeffnet
//   Fehlerfall:  Automat ausser Betrieb -> keine Ausgabe, Schranke bleibt zu
class TstTicketAutomat : public QObject
{
    Q_OBJECT

private slots:
    void init();
    void cleanup();

    void ticketAusgabe_automatBereit_trueUndSchrankeOffen();
    void ticketAusgabe_automatAusserBetrieb_falseUndSchrankeZu();
    void ticketDrucken_ausdruck_enthaeltQrCodeUndKennzeichen();
    void ticketDrucken_ausdruck_enthaeltStellplatzEbeneUndRoute();

private:
    std::unique_ptr<Schranke> schranke_;
    std::unique_ptr<TicketVerwaltung> verwaltung_;
    std::unique_ptr<TicketAutomat> automat_;

    const Ticket& testTicket(const std::string& stellplatz);
};

void TstTicketAutomat::init()
{
    schranke_ = std::make_unique<Schranke>(SchrankenTyp::Einfahrt);
    verwaltung_ = std::make_unique<TicketVerwaltung>();
    automat_ = std::make_unique<TicketAutomat>(*schranke_);
}

void TstTicketAutomat::cleanup()
{
    automat_.reset();
    verwaltung_.reset();
    schranke_.reset();
}

const Ticket& TstTicketAutomat::testTicket(const std::string& stellplatz)
{
    verwaltung_->setZielPunkt(stellplatz);
    return verwaltung_->TicketErstellen("B-AB 1234");
}

void TstTicketAutomat::ticketAusgabe_automatBereit_trueUndSchrankeOffen()
{
    QVERIFY(automat_->ticketAusgabe(testTicket("5")));

    QVERIFY(schranke_->istOffen());
    QCOMPARE(automat_->getAnzahlAusgegeben(), std::size_t(1));
}

void TstTicketAutomat::ticketAusgabe_automatAusserBetrieb_falseUndSchrankeZu()
{
    automat_->setStatus(false);

    QTest::ignoreMessage(QtWarningMsg, "Ticketautomat (Einfahrt) ist nicht verfuegbar.");
    QVERIFY(!automat_->ticketAusgabe(testTicket("5")));
    QVERIFY(!schranke_->istOffen());
}

void TstTicketAutomat::ticketDrucken_ausdruck_enthaeltQrCodeUndKennzeichen()
{
    const std::string ausdruck = automat_->ticketDrucken(testTicket("5"));

    QVERIFY(ausdruck.find("QR-Code:    SP-000001") != std::string::npos);
    QVERIFY(ausdruck.find("Kennzeichen: B-AB 1234") != std::string::npos);
}

void TstTicketAutomat::ticketDrucken_ausdruck_enthaeltStellplatzEbeneUndRoute()
{
    const Ticket& ticket = testTicket("5");

    const std::string ausdruck = automat_->ticketDrucken(ticket);

    QVERIFY(ausdruck.find("Stellplatz: 5 (Ebene 0)") != std::string::npos);

    const std::string erwarteteRoute = "Route:      " + ticket.getRoute();

    QVERIFY(ausdruck.find(erwarteteRoute) != std::string::npos);
}

QTEST_APPLESS_MAIN(TstTicketAutomat)
#include "tst_ticketautomat.moc"
