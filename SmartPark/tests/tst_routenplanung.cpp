#include <QtTest>

#include "RoutenPlanung.h"
#include "Ticket.h"

#include <string>
#include <vector>

// Komponententest der Klasse RoutenPlanung (A*-Wegberechnung ueber drei Ebenen).
//
// Black-Box: Aequivalenzklassen fuer die Eingabe "zugewiesener Stellplatz"
// (Parkhaus mit 3 Ebenen zu je 16 Stellplaetzen = 1..48, SE1-Dokument 3.1).
// Die Ebenen werden unterschiedlich behandelt (Ebene 1 und 2 nur ueber die Rampe),
// deshalb ist der gueltige Bereich in drei gAEK aufgeteilt (Folie: "Werte einer AEK
// werden vermutlich nicht gleichwertig behandelt -> Aufspaltung der AEK").
//   gAEK1: 1 <= Stellplatz <= 16    (Ebene 0)        -> Route ohne Rampe
//   gAEK2: 17 <= Stellplatz <= 32   (Ebene 1)        -> Route ueber die Rampe
//   gAEK3: 33 <= Stellplatz <= 48   (Ebene 2)        -> Route ueber die Rampe
//   uAEK1: Stellplatz < 1                            -> keine Route
//   uAEK2: Stellplatz > 48                           -> keine Route
//   uAEK3: keine Zahl (z.B. "abc")                   -> keine Route
// Grenzwertanalyse: 0 | 1 und 48 | 49
//
//   Testfall | AEK   | Eingabe | Erwartung
//   TF1      | gAEK1 | "1"     | Route, Ebene 0 (untere Grenze)
//   TF6      | gAEK3 | "48"    | Route ueber Rampe zu Ebene 2 (obere Grenze)
//   TF7      | uAEK1 | "0"     | keine Route (Grenze)
//   TF9      | uAEK2 | "49"    | keine Route (Grenze)
//   TF10     | uAEK3 | "abc"   | keine Route
// gAEK2 (Ebene 1, ueber die Rampe) prueft getPfad_stellplatz17_wechseltUeberRampeAufEbene1.
class TstRoutenPlanung : public QObject
{
    Q_OBJECT

private slots:
    void routeBerechnen_TF1_ebene0UntereGrenze1();
    void routeBerechnen_TF6_ebene2ObereGrenze48();

    void routeBerechnen_TF7_grenzwert0_false();
    void routeBerechnen_TF9_grenzwert49_false();
    void routeBerechnen_TF10_keineZahl_false();


    void getPfad_stellplatz1_vonEinfahrtZumStellplatz();
    void getPfad_stellplatz17_wechseltUeberRampeAufEbene1();


private:
    static std::string routeFuer(const std::string& stellplatz);
};

std::string TstRoutenPlanung::routeFuer(const std::string& stellplatz)
{
    const Ticket ticket(stellplatz);
    RoutenPlanung planung(ticket);
    planung.routeBerechnen();
    return planung.routeAnzeigen();
}

// Kuerzeste Wege: Laenge = Manhattan-Distanz (+ Ebenenwechsel), jeweils nachgerechnet.
void TstRoutenPlanung::routeBerechnen_TF1_ebene0UntereGrenze1()
{
    QCOMPARE(routeFuer("1"),
             std::string("Einfahrt -> 1x rechts -> 2x unten -> Stellplatz 1"));
}

void TstRoutenPlanung::routeBerechnen_TF6_ebene2ObereGrenze48()
{
    QCOMPARE(routeFuer("48"),
             std::string("Einfahrt -> 9x rechts -> Rampe hoch zu Ebene 2 -> 4x links -> 2x unten "
                         "-> 4x rechts -> 1x unten -> Stellplatz 48"));
}

void TstRoutenPlanung::routeBerechnen_TF7_grenzwert0_false()
{
    const Ticket ticket("0");
    RoutenPlanung planung(ticket);

    QTest::ignoreMessage(QtWarningMsg, "RoutenPlanung: Stellplatz '0' existiert nicht.");
    QVERIFY(!planung.routeBerechnen());
}

void TstRoutenPlanung::routeBerechnen_TF9_grenzwert49_false()
{
    const Ticket ticket("49");
    RoutenPlanung planung(ticket);

    QTest::ignoreMessage(QtWarningMsg, "RoutenPlanung: Stellplatz '49' existiert nicht.");
    QVERIFY(!planung.routeBerechnen());
}

void TstRoutenPlanung::routeBerechnen_TF10_keineZahl_false()
{
    const Ticket ticket("abc");
    RoutenPlanung planung(ticket);

    QTest::ignoreMessage(QtWarningMsg, "RoutenPlanung: Stellplatz 'abc' existiert nicht.");
    QVERIFY(!planung.routeBerechnen());
}

void TstRoutenPlanung::getPfad_stellplatz1_vonEinfahrtZumStellplatz()
{
    const Ticket ticket("1");
    RoutenPlanung planung(ticket);

    QVERIFY(planung.routeBerechnen());

    const std::vector<RoutenPlanung::Feld>& pfad = planung.getPfad();

    QCOMPARE(pfad.size(), std::size_t(4));

    QVERIFY(pfad.front() == (RoutenPlanung::Feld{0, 0, 0}));
    QVERIFY(pfad.back() == (RoutenPlanung::Feld{0, 2, 1}));
}

// 9 Felder zur Rampe, 1 Ebenenwechsel, 8 + 1 Felder auf Ebene 1 = 19 Schritte
void TstRoutenPlanung::getPfad_stellplatz17_wechseltUeberRampeAufEbene1()
{
    const Ticket ticket("17");
    RoutenPlanung planung(ticket);

    QVERIFY(planung.routeBerechnen());

    const std::vector<RoutenPlanung::Feld>& pfad = planung.getPfad();
    QCOMPARE(pfad.size(), std::size_t(20));
    QVERIFY(pfad[9] == (RoutenPlanung::Feld{0, 0, 9}));
    QVERIFY(pfad[10] == (RoutenPlanung::Feld{1, 0, 9}));
    QVERIFY(pfad.back() == (RoutenPlanung::Feld{1, 1, 1}));
}

QTEST_APPLESS_MAIN(TstRoutenPlanung)
#include "tst_routenplanung.moc"
