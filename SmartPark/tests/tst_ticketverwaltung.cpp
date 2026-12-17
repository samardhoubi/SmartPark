#include <QtTest>
#include <QTemporaryDir>

#include "Ticket.h"
#include "TicketVerwaltung.h"

#include <fstream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

// Komponententest der Klasse TicketVerwaltung.
// Black-Box (anwendungsfallbasiert): UC #2 Ticket anfragen, Erfolgs- und Fehlerfaelle.
class TstTicketVerwaltung : public QObject
{
    Q_OBJECT

private slots:
    void init();
    void cleanup();

    void ticketErstellen_mitZielPunkt_ticketVollstaendig();
    void ticketErstellen_zweiTickets_eindeutigeQrCodes();
    void ticketErstellen_ohneZielPunkt_wirftException();
    void ticketErstellen_kennzeichenHatGueltigesTicket_wirftException();
    void ticketErstellen_nachEntwerten_neuesTicketMoeglich();

    void ticketEntwerten_zweimal_zweitesMalFalse();


    void ticketSpeichern_zweiTickets_zweiZeilenInDatei();

private:
    std::unique_ptr<TicketVerwaltung> verwaltung_;

    const Ticket& ticketFuer(const std::string& stellplatz, const std::string& kennzeichen);
};

void TstTicketVerwaltung::init()
{
    verwaltung_ = std::make_unique<TicketVerwaltung>();
}

void TstTicketVerwaltung::cleanup()
{
    verwaltung_.reset();
}

const Ticket& TstTicketVerwaltung::ticketFuer(const std::string& stellplatz, const std::string& kennzeichen)
{
    verwaltung_->setZielPunkt(stellplatz);
    return verwaltung_->TicketErstellen(kennzeichen);
}

void TstTicketVerwaltung::ticketErstellen_mitZielPunkt_ticketVollstaendig()
{
    const Ticket& ticket = ticketFuer("3", "B-AB 1234");

    QCOMPARE(ticket.getQrCode(), std::string("SP-000001"));
    QCOMPARE(ticket.getKennzeichen(), std::string("B-AB 1234"));
    QCOMPARE(ticket.getZugewiesenerStellplatz(), std::string("3"));
    QCOMPARE(ticket.getStatus(), TicketStatus::Gueltig);
    QCOMPARE(ticket.getRoute(), std::string("Einfahrt -> 3x rechts -> 2x unten -> Stellplatz 3"));
}

void TstTicketVerwaltung::ticketErstellen_zweiTickets_eindeutigeQrCodes()
{
    const Ticket& erstes = ticketFuer("1", "B-AB 1");
    const Ticket& zweites = ticketFuer("2", "B-AB 2");

    QCOMPARE(erstes.getQrCode(), std::string("SP-000001"));
    QCOMPARE(zweites.getQrCode(), std::string("SP-000002"));
}

void TstTicketVerwaltung::ticketErstellen_ohneZielPunkt_wirftException()
{
    QVERIFY_THROWS_EXCEPTION(std::runtime_error, verwaltung_->TicketErstellen("B-AB 1"));
}

// Ein Fahrzeug kann nicht zwei gueltige Tickets gleichzeitig haben
void TstTicketVerwaltung::ticketErstellen_kennzeichenHatGueltigesTicket_wirftException()
{
    ticketFuer("1", "B-AB 1");
    verwaltung_->setZielPunkt("2");

    QVERIFY_THROWS_EXCEPTION(std::runtime_error, verwaltung_->TicketErstellen("B-AB 1"));
}

void TstTicketVerwaltung::ticketErstellen_nachEntwerten_neuesTicketMoeglich()
{
    const Ticket& erstes = ticketFuer("1", "B-AB 1");
    verwaltung_->ticketEntwerten(erstes.getQrCode());

    const Ticket& zweites = ticketFuer("1", "B-AB 1");

    QCOMPARE(zweites.getStatus(), TicketStatus::Gueltig);
}

void TstTicketVerwaltung::ticketEntwerten_zweimal_zweitesMalFalse()
{
    const Ticket& ticket = ticketFuer("1", "B-AB 1");

    QVERIFY(verwaltung_->ticketEntwerten(ticket.getQrCode()));
    QVERIFY(!verwaltung_->ticketEntwerten(ticket.getQrCode()));
    QVERIFY(!verwaltung_->TicketStatusPrufen(ticket.getQrCode()));
}

void TstTicketVerwaltung::ticketSpeichern_zweiTickets_zweiZeilenInDatei()
{
    QTemporaryDir ordner;
    QVERIFY(ordner.isValid());
    const std::string pfad = ordner.filePath("tickets.txt").toStdString();
    ticketFuer("1", "B-AB 1");
    ticketFuer("5", "HH-X 7");

    QVERIFY(verwaltung_->TicketSpeichern(pfad));

    std::ifstream datei(pfad);
    std::vector<std::string> zeilen;
    for (std::string zeile; std::getline(datei, zeile);) {
        zeilen.push_back(zeile);
    }
    QCOMPARE(zeilen.size(), std::size_t(2));
    QCOMPARE(zeilen[0], std::string("SP-000001;B-AB 1;gueltig;1;Einfahrt -> 1x rechts -> 2x unten -> Stellplatz 1"));
    QCOMPARE(zeilen[1], std::string("SP-000002;HH-X 7;gueltig;5;Einfahrt -> 6x rechts -> 2x unten -> Stellplatz 5"));
}

QTEST_APPLESS_MAIN(TstTicketVerwaltung)
#include "tst_ticketverwaltung.moc"
