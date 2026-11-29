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
//   uAEK3: keine Zahl (z.B. "abc", "3a")             -> keine Route
//   uAEK4: leerer Text                               -> keine Route
// Grenzwertanalyse: 0 | 1, 16 | 17, 32 | 33, 48 | 49
//
//   Testfall | AEK   | Eingabe | Erwartung
//   TF1      | gAEK1 | "1"     | Route, Ebene 0 (untere Grenze)
//   TF2      | gAEK1 | "16"    | Route, Ebene 0 (obere Grenze)
//   TF3      | gAEK2 | "17"    | Route ueber Rampe zu Ebene 1 (untere Grenze)
//   TF4      | gAEK2 | "32"    | Route ueber Rampe zu Ebene 1 (obere Grenze)
//   TF5      | gAEK3 | "33"    | Route ueber Rampe zu Ebene 2 (untere Grenze)
//   TF6      | gAEK3 | "48"    | Route ueber Rampe zu Ebene 2 (obere Grenze)
//   TF7      | uAEK1 | "0"     | keine Route (Grenze)
//   TF8      | uAEK1 | "-1"    | keine Route
//   TF9      | uAEK2 | "49"    | keine Route (Grenze)
//   TF10     | uAEK3 | "abc"   | keine Route
//   TF11     | uAEK3 | "3a"    | keine Route
//   TF12     | uAEK4 | ""      | keine Route
class TstRoutenPlanung : public QObject
{
    Q_OBJECT

private slots:
    // gueltige Aequivalenzklassen (Grenzwerte je Ebene)
    void routeBerechnen_TF1_ebene0UntereGrenze1();
    void routeBerechnen_TF2_ebene0ObereGrenze16();
    void routeBerechnen_TF3_ebene1UntereGrenze17();
    void routeBerechnen_TF4_ebene1ObereGrenze32();
    void routeBerechnen_TF5_ebene2UntereGrenze33();
    void routeBerechnen_TF6_ebene2ObereGrenze48();

    // ungueltige Aequivalenzklassen (je Testfall genau eine uAEK)
    void routeBerechnen_TF7_grenzwert0_false();
    void routeBerechnen_TF8_negativ_false();
    void routeBerechnen_TF9_grenzwert49_false();
    void routeBerechnen_TF10_keineZahl_false();
    void routeBerechnen_TF11_zahlMitText_false();
    void routeBerechnen_TF12_leer_false();

    // Ebene eines Stellplatzes (Ticketinhalt "zugewiesene Ebene")
    void ebeneVonStellplatz_grenzenDerEbenen();
    void ebeneVonStellplatz_ungueltig_minusEins();

    // Pfad und Grundrisse fuer die grafische Anzeige
    void getPfad_stellplatz1_vonEinfahrtZumStellplatz();
    void getPfad_stellplatz17_wechseltUeberRampeAufEbene1();
    void getPfad_ungueltigerStellplatz_leer();
    void grundriss_dreiEbenenMit48Stellplaetzen();

    // Zustand
    void routeAnzeigen_ohneBerechnung_leer();
    void routeBerechnen_fehlschlag_loeschtAlteRoute();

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
             std::string("Einfahrt -> 1x rechts -> 1x unten -> Stellplatz 1"));
}

void TstRoutenPlanung::routeBerechnen_TF2_ebene0ObereGrenze16()
{
    QCOMPARE(routeFuer("16"),
             std::string("Einfahrt -> 5x rechts -> 2x unten -> 4x rechts -> 1x unten -> Stellplatz 16"));
}

void TstRoutenPlanung::routeBerechnen_TF3_ebene1UntereGrenze17()
{
    QCOMPARE(routeFuer("17"),
             std::string("Einfahrt -> 9x rechts -> Rampe hoch zu Ebene 1 -> 8x links -> 1x unten "
                         "-> Stellplatz 17"));
}

void TstRoutenPlanung::routeBerechnen_TF4_ebene1ObereGrenze32()
{
    QCOMPARE(routeFuer("32"),
             std::string("Einfahrt -> 9x rechts -> Rampe hoch zu Ebene 1 -> 4x links -> 2x unten "
                         "-> 4x rechts -> 1x unten -> Stellplatz 32"));
}

void TstRoutenPlanung::routeBerechnen_TF5_ebene2UntereGrenze33()
{
    QCOMPARE(routeFuer("33"),
             std::string("Einfahrt -> 9x rechts -> Rampe hoch zu Ebene 2 -> 8x links -> 1x unten "
                         "-> Stellplatz 33"));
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

void TstRoutenPlanung::routeBerechnen_TF8_negativ_false()
{
    const Ticket ticket("-1");
    RoutenPlanung planung(ticket);

    QTest::ignoreMessage(QtWarningMsg, "RoutenPlanung: Stellplatz '-1' existiert nicht.");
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

void TstRoutenPlanung::routeBerechnen_TF11_zahlMitText_false()
{
    const Ticket ticket("3a");
    RoutenPlanung planung(ticket);

    QTest::ignoreMessage(QtWarningMsg, "RoutenPlanung: Stellplatz '3a' existiert nicht.");
    QVERIFY(!planung.routeBerechnen());
}

void TstRoutenPlanung::routeBerechnen_TF12_leer_false()
{
    const Ticket ticket("");
    RoutenPlanung planung(ticket);

    QTest::ignoreMessage(QtWarningMsg, "RoutenPlanung: Stellplatz '' existiert nicht.");
    QVERIFY(!planung.routeBerechnen());
}

void TstRoutenPlanung::ebeneVonStellplatz_grenzenDerEbenen()
{
    QCOMPARE(RoutenPlanung::ebeneVonStellplatz("1"), 0);
    QCOMPARE(RoutenPlanung::ebeneVonStellplatz("16"), 0);
    QCOMPARE(RoutenPlanung::ebeneVonStellplatz("17"), 1);
    QCOMPARE(RoutenPlanung::ebeneVonStellplatz("32"), 1);
    QCOMPARE(RoutenPlanung::ebeneVonStellplatz("33"), 2);
    QCOMPARE(RoutenPlanung::ebeneVonStellplatz("48"), 2);
}

void TstRoutenPlanung::ebeneVonStellplatz_ungueltig_minusEins()
{
    QCOMPARE(RoutenPlanung::ebeneVonStellplatz("0"), -1);
    QCOMPARE(RoutenPlanung::ebeneVonStellplatz("49"), -1);
    QCOMPARE(RoutenPlanung::ebeneVonStellplatz("abc"), -1);
}

void TstRoutenPlanung::getPfad_stellplatz1_vonEinfahrtZumStellplatz()
{
    const Ticket ticket("1");
    RoutenPlanung planung(ticket);

    QVERIFY(planung.routeBerechnen());

    const std::vector<RoutenPlanung::Feld>& pfad = planung.getPfad();
    QCOMPARE(pfad.size(), std::size_t(3));                     // Einfahrt + 2 Schritte
    QVERIFY(pfad.front() == (RoutenPlanung::Feld{0, 0, 0}));   // Einfahrt "E"
    QVERIFY(pfad.back() == (RoutenPlanung::Feld{0, 1, 1}));    // Stellplatz 1
}

// 9 Felder zur Rampe, 1 Ebenenwechsel, 8 + 1 Felder auf Ebene 1 = 19 Schritte
void TstRoutenPlanung::getPfad_stellplatz17_wechseltUeberRampeAufEbene1()
{
    const Ticket ticket("17");
    RoutenPlanung planung(ticket);

    QVERIFY(planung.routeBerechnen());

    const std::vector<RoutenPlanung::Feld>& pfad = planung.getPfad();
    QCOMPARE(pfad.size(), std::size_t(20));
    QVERIFY(pfad[9] == (RoutenPlanung::Feld{0, 0, 9}));        // Rampe Ebene 0
    QVERIFY(pfad[10] == (RoutenPlanung::Feld{1, 0, 9}));       // Rampe Ebene 1
    QVERIFY(pfad.back() == (RoutenPlanung::Feld{1, 1, 1}));    // Stellplatz 17
}

void TstRoutenPlanung::getPfad_ungueltigerStellplatz_leer()
{
    const Ticket ticket("49");
    RoutenPlanung planung(ticket);

    QTest::ignoreMessage(QtWarningMsg, "RoutenPlanung: Stellplatz '49' existiert nicht.");
    QVERIFY(!planung.routeBerechnen());
    QVERIFY(planung.getPfad().empty());
}

void TstRoutenPlanung::grundriss_dreiEbenenMit48Stellplaetzen()
{
    QCOMPARE(RoutenPlanung::getAnzahlEbenen(), 3);
    QCOMPARE(RoutenPlanung::getAnzahlStellplaetze(), 48);
}

void TstRoutenPlanung::routeAnzeigen_ohneBerechnung_leer()
{
    const Ticket ticket("1");
    const RoutenPlanung planung(ticket);

    QVERIFY(planung.routeAnzeigen().empty());
}

void TstRoutenPlanung::routeBerechnen_fehlschlag_loeschtAlteRoute()
{
    const Ticket ticket("49");
    RoutenPlanung planung(ticket);

    QTest::ignoreMessage(QtWarningMsg, "RoutenPlanung: Stellplatz '49' existiert nicht.");
    QVERIFY(!planung.routeBerechnen());
    QVERIFY(planung.routeAnzeigen().empty());
}

QTEST_APPLESS_MAIN(TstRoutenPlanung)
#include "tst_routenplanung.moc"
