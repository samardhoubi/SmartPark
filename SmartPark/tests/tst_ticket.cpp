#include <QtTest>

#include "Ticket.h"
#include "TicketVerwaltung.h"

#include <chrono>
#include <string>

// Komponententest der Klasse Ticket (Datentraeger).
// Black-Box: Anfangszustand laut Klassenbeschreibung 9.1.4 (Werte gesetzt, Ticket gueltig).
class TstTicket : public QObject
{
    Q_OBJECT

private slots:
    void konstruktor_mitStellplatzUndKennzeichen_gesetzt();
    void konstruktor_neuesTicket_istGueltig();
};

void TstTicket::konstruktor_mitStellplatzUndKennzeichen_gesetzt()
{
    const Ticket ticket("7", "B-AB 1234");

    QCOMPARE(ticket.getZugewiesenerStellplatz(), std::string("7"));
    QCOMPARE(ticket.getKennzeichen(), std::string("B-AB 1234"));
}

void TstTicket::konstruktor_neuesTicket_istGueltig()
{
    const Ticket ticket("7", "B-AB 1234");

    QCOMPARE(ticket.getStatus(), TicketStatus::Gueltig);
    QCOMPARE(ticket.getStatusText(), std::string("gueltig"));
}

QTEST_APPLESS_MAIN(TstTicket)
#include "tst_ticket.moc"
