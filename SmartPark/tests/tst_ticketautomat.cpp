#include <QtTest>

#include "Ticket.h"
#include "TicketAutomat.h"
#include "TicketVerwaltung.h"
#include "parkhausverwaltung.h"
#include "schranke.h"

#include <memory>
#include <string>

// Komponententest der Klasse TicketAutomat.
// Black-Box (anwendungsfallbasiert): UC #3 Ticket drucken.
//   Erfolgsfall: Automat bereit       -> Ticket wird gedruckt und ausgegeben
//   Fehlerfall:  Automat ausser Betrieb -> keine Ausgabe
class TstTicketAutomat : public QObject
{
    Q_OBJECT

private slots:
    void init();
    void cleanup();

    void konstruktor_neuerAutomat_istBereit();
    void ticketAusgabe_automatBereit_true();
    void ticketAusgabe_automatAusserBetrieb_false();
    void ticketDrucken_ausdruck_enthaeltQrCode();
    void ticketDrucken_ausdruck_enthaeltStellplatzUndRoute();
    void ticketDrucken_stellplatzEbene1_zeigtEbene();

private:
    std::unique_ptr<ParkhausVerwaltung> parkhaus_;
    std::unique_ptr<Schranke> einfahrt_;
    std::unique_ptr<Schranke> ausfahrt_;
    std::unique_ptr<TicketVerwaltung> verwaltung_;  // liefert vollstaendige Testtickets
    std::unique_ptr<TicketAutomat> automat_;

    const Ticket& testTicket();
};

void TstTicketAutomat::init()
{
    parkhaus_ = std::make_unique<ParkhausVerwaltung>();
    einfahrt_ = std::make_unique<Schranke>();
    ausfahrt_ = std::make_unique<Schranke>();
    verwaltung_ = std::make_unique<TicketVerwaltung>(*parkhaus_);
    automat_ = std::make_unique<TicketAutomat>(*parkhaus_, *einfahrt_, *ausfahrt_);
}

void TstTicketAutomat::cleanup()
{
    automat_.reset();
    verwaltung_.reset();
    ausfahrt_.reset();
    einfahrt_.reset();
    parkhaus_.reset();
}

const Ticket& TstTicketAutomat::testTicket()
{
    verwaltung_->setZielPunkt("5");
    return verwaltung_->TicketErstellen();
}

void TstTicketAutomat::konstruktor_neuerAutomat_istBereit()
{
    QVERIFY(automat_->getStatus());
}

void TstTicketAutomat::ticketAusgabe_automatBereit_true()
{
    QVERIFY(automat_->ticketAusgabe(testTicket()));
}

void TstTicketAutomat::ticketAusgabe_automatAusserBetrieb_false()
{
    automat_->setStatus(false);

    QTest::ignoreMessage(QtWarningMsg, "Ticketautomat (Einfahrt) ist nicht verfuegbar.");
    QVERIFY(!automat_->ticketAusgabe(testTicket()));
}

void TstTicketAutomat::ticketDrucken_ausdruck_enthaeltQrCode()
{
    const std::string ausdruck = automat_->ticketDrucken(testTicket());

    QVERIFY(ausdruck.find("QR-Code:    SP-000001") != std::string::npos);
}

void TstTicketAutomat::ticketDrucken_ausdruck_enthaeltStellplatzUndRoute()
{
    const std::string ausdruck = automat_->ticketDrucken(testTicket());

    QVERIFY(ausdruck.find("Stellplatz: 5 (Ebene 0)") != std::string::npos);
    QVERIFY(ausdruck.find("Route:      Einfahrt -> 6x rechts -> 1x unten -> Stellplatz 5")
            != std::string::npos);
}

// SE1-Dokument 4.3: das Ticket enthaelt die zugewiesene Ebene
void TstTicketAutomat::ticketDrucken_stellplatzEbene1_zeigtEbene()
{
    verwaltung_->setZielPunkt("20");
    const std::string ausdruck = automat_->ticketDrucken(verwaltung_->TicketErstellen());

    QVERIFY(ausdruck.find("Stellplatz: 20 (Ebene 1)") != std::string::npos);
    QVERIFY(ausdruck.find("Rampe hoch zu Ebene 1") != std::string::npos);
}

QTEST_APPLESS_MAIN(TstTicketAutomat)
#include "tst_ticketautomat.moc"
