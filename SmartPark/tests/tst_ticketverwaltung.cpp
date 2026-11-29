#include <QtTest>
#include <QTemporaryDir>

#include "Ticket.h"
#include "TicketVerwaltung.h"
#include "parkhausverwaltung.h"

#include <fstream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

// Komponententest der Klasse TicketVerwaltung.
// Hinweis: QVERIFY_THROWS_EXCEPTION ist der Qt-6-Nachfolger von QVERIFY_EXCEPTION_THROWN
// (Vorlesungsfolien); seit Qt 6.3 ist der alte Name veraltet.
// Black-Box (anwendungsfallbasiert): UC #2 Ticket anfragen, Erfolgs- und Fehlerfaelle.
class TstTicketVerwaltung : public QObject
{
    Q_OBJECT

private slots:
    void init();
    void cleanup();

    // TicketErstellen()
    void ticketErstellen_mitZielPunkt_ticketVollstaendig();
    void ticketErstellen_zweiTickets_eindeutigeQrCodes();
    void ticketErstellen_ohneZielPunkt_wirftException();
    void ticketErstellen_zielPunktVerbraucht_wirftException();
    void ticketErstellen_ungueltigerStellplatz_wirftException();

    // TicketStatusPrufen() / ticketEntwerten()
    void ticketStatusPrufen_neuesTicket_true();
    void ticketStatusPrufen_unbekannterQrCode_false();
    void ticketStatusPrufen_nachEntwerten_false();
    void ticketEntwerten_zweimal_zweitesMalFalse();
    void ticketEntwerten_unbekannterQrCode_false();

    // TicketSpeichern()
    void ticketSpeichern_zweiTickets_zweiZeilenInDatei();
    void ticketSpeichern_ordnerFehlt_false();

private:
    std::unique_ptr<ParkhausVerwaltung> parkhaus_;
    std::unique_ptr<TicketVerwaltung> verwaltung_;

    const Ticket& ticketFuerStellplatz(const std::string& stellplatz);
};

void TstTicketVerwaltung::init()
{
    parkhaus_ = std::make_unique<ParkhausVerwaltung>();
    verwaltung_ = std::make_unique<TicketVerwaltung>(*parkhaus_);
}

void TstTicketVerwaltung::cleanup()
{
    verwaltung_.reset();
    parkhaus_.reset();
}

const Ticket& TstTicketVerwaltung::ticketFuerStellplatz(const std::string& stellplatz)
{
    verwaltung_->setZielPunkt(stellplatz);
    return verwaltung_->TicketErstellen();
}

void TstTicketVerwaltung::ticketErstellen_mitZielPunkt_ticketVollstaendig()
{
    const Ticket& ticket = ticketFuerStellplatz("3");

    QCOMPARE(ticket.getQrCode(), std::string("SP-000001"));
    QCOMPARE(ticket.getZugewiesenerStellplatz(), std::string("3"));
    QCOMPARE(ticket.getStatus(), TicketStatus::Gueltig);
    QCOMPARE(ticket.getRoute(),
             std::string("Einfahrt -> 3x rechts -> 1x unten -> Stellplatz 3"));
}

void TstTicketVerwaltung::ticketErstellen_zweiTickets_eindeutigeQrCodes()
{
    const Ticket& erstes = ticketFuerStellplatz("1");
    const Ticket& zweites = ticketFuerStellplatz("2");

    QCOMPARE(erstes.getQrCode(), std::string("SP-000001"));
    QCOMPARE(zweites.getQrCode(), std::string("SP-000002"));
}

void TstTicketVerwaltung::ticketErstellen_ohneZielPunkt_wirftException()
{
    QVERIFY_THROWS_EXCEPTION(std::runtime_error, verwaltung_->TicketErstellen());
}

// Derselbe Stellplatz darf nicht zweimal vergeben werden.
void TstTicketVerwaltung::ticketErstellen_zielPunktVerbraucht_wirftException()
{
    ticketFuerStellplatz("1");

    QVERIFY_THROWS_EXCEPTION(std::runtime_error, verwaltung_->TicketErstellen());
}

// UC #5 Fehlerfall: keine Route berechenbar -> kein Ticket
void TstTicketVerwaltung::ticketErstellen_ungueltigerStellplatz_wirftException()
{
    verwaltung_->setZielPunkt("49");  // das Parkhaus hat nur 48 Stellplaetze

    QTest::ignoreMessage(QtWarningMsg, "RoutenPlanung: Stellplatz '49' existiert nicht.");
    QVERIFY_THROWS_EXCEPTION(std::runtime_error, verwaltung_->TicketErstellen());
}

void TstTicketVerwaltung::ticketStatusPrufen_neuesTicket_true()
{
    const Ticket& ticket = ticketFuerStellplatz("1");

    QVERIFY(verwaltung_->TicketStatusPrufen(ticket.getQrCode()));
}

void TstTicketVerwaltung::ticketStatusPrufen_unbekannterQrCode_false()
{
    ticketFuerStellplatz("1");

    QTest::ignoreMessage(QtWarningMsg, "Ticket SP-999999 ist unbekannt.");
    QVERIFY(!verwaltung_->TicketStatusPrufen("SP-999999"));
}

void TstTicketVerwaltung::ticketStatusPrufen_nachEntwerten_false()
{
    const Ticket& ticket = ticketFuerStellplatz("1");

    QVERIFY(verwaltung_->ticketEntwerten(ticket.getQrCode()));
    QVERIFY(!verwaltung_->TicketStatusPrufen(ticket.getQrCode()));
}

void TstTicketVerwaltung::ticketEntwerten_zweimal_zweitesMalFalse()
{
    const Ticket& ticket = ticketFuerStellplatz("1");

    QVERIFY(verwaltung_->ticketEntwerten(ticket.getQrCode()));
    QVERIFY(!verwaltung_->ticketEntwerten(ticket.getQrCode()));
}

void TstTicketVerwaltung::ticketEntwerten_unbekannterQrCode_false()
{
    QVERIFY(!verwaltung_->ticketEntwerten("SP-999999"));
}

void TstTicketVerwaltung::ticketSpeichern_zweiTickets_zweiZeilenInDatei()
{
    QTemporaryDir ordner;
    QVERIFY(ordner.isValid());
    const std::string pfad = ordner.filePath("tickets.txt").toStdString();
    ticketFuerStellplatz("1");
    ticketFuerStellplatz("5");

    QVERIFY(verwaltung_->TicketSpeichern(pfad));

    std::ifstream datei(pfad);
    std::vector<std::string> zeilen;
    for (std::string zeile; std::getline(datei, zeile);) {
        zeilen.push_back(zeile);
    }
    QCOMPARE(zeilen.size(), std::size_t(2));
    QCOMPARE(zeilen[0],
             std::string("SP-000001;gueltig;1;Einfahrt -> 1x rechts -> 1x unten -> Stellplatz 1"));
    QCOMPARE(zeilen[1],
             std::string("SP-000002;gueltig;5;Einfahrt -> 6x rechts -> 1x unten -> Stellplatz 5"));
}

void TstTicketVerwaltung::ticketSpeichern_ordnerFehlt_false()
{
    QTemporaryDir ordner;
    QVERIFY(ordner.isValid());
    const std::string pfad = ordner.filePath("gibtEsNicht/tickets.txt").toStdString();
    const std::string warnung = "Fehler beim Speichern der Tickets in '" + pfad + "'.";

    QTest::ignoreMessage(QtWarningMsg, warnung.c_str());
    QVERIFY(!verwaltung_->TicketSpeichern(pfad));
}

QTEST_APPLESS_MAIN(TstTicketVerwaltung)
#include "tst_ticketverwaltung.moc"
