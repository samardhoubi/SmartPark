#include <QtTest>

#include "Ticket.h"
#include "TicketVerwaltung.h"
#include "parkhausverwaltung.h"

#include <chrono>
#include <string>

// Komponententest der Klasse Ticket (Datentraeger).
// Black-Box: Pruefung des Anfangszustands laut Klassenbeschreibung 9.1.4.
class TstTicket : public QObject
{
    Q_OBJECT

private slots:
    void konstruktor_ohneStellplatz_felderLeer();
    void konstruktor_mitStellplatz_stellplatzGesetzt();
    void konstruktor_neuesTicket_istGueltig();
    void konstruktor_erstellungsZeit_istJetzt();
    void getStatusText_nachEntwerten_istVerwendet();
};

void TstTicket::konstruktor_ohneStellplatz_felderLeer()
{
    const Ticket ticket;

    QVERIFY(ticket.getQrCode().empty());
    QVERIFY(ticket.getZugewiesenerStellplatz().empty());
    QVERIFY(ticket.getRoute().empty());
}

void TstTicket::konstruktor_mitStellplatz_stellplatzGesetzt()
{
    const Ticket ticket("7");

    QCOMPARE(ticket.getZugewiesenerStellplatz(), std::string("7"));
}

void TstTicket::konstruktor_neuesTicket_istGueltig()
{
    const Ticket ticket("7");

    QCOMPARE(ticket.getStatus(), TicketStatus::Gueltig);
    QCOMPARE(ticket.getStatusText(), std::string("gueltig"));
}

void TstTicket::konstruktor_erstellungsZeit_istJetzt()
{
    const auto vorher = std::chrono::system_clock::now();
    const Ticket ticket("7");
    const auto nachher = std::chrono::system_clock::now();

    QVERIFY(ticket.getErstellungsZeit() >= vorher);
    QVERIFY(ticket.getErstellungsZeit() <= nachher);
}

// Der Status kann nur ueber die TicketVerwaltung geaendert werden (friend),
// deshalb wird sie hier als Hilfsmittel verwendet.
void TstTicket::getStatusText_nachEntwerten_istVerwendet()
{
    ParkhausVerwaltung parkhaus;
    TicketVerwaltung verwaltung(parkhaus);
    verwaltung.setZielPunkt("1");
    const Ticket& ticket = verwaltung.TicketErstellen();

    verwaltung.ticketEntwerten(ticket.getQrCode());

    QCOMPARE(ticket.getStatus(), TicketStatus::Verwendet);
    QCOMPARE(ticket.getStatusText(), std::string("verwendet"));
}

QTEST_APPLESS_MAIN(TstTicket)
#include "tst_ticket.moc"
