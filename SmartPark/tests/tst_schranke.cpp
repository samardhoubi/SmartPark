#include <QtTest>

#include "schranke.h"

// Komponententest der Klasse Schranke (Aktor mit Motor).
// Black-Box (anwendungsfallbasiert): Einfahrt und Ausfahrt
//   Erfolgsfall: Freigabe vorhanden -> Motor oeffnet, nach Durchfahrt schliesst er
//   Fehlerfall:  keine Freigabe     -> Schranke bleibt geschlossen
class TstSchranke : public QObject
{
    Q_OBJECT

private slots:
    void konstruktor_neueSchranke_istZuUndMotorStillstand();
    void konstruktor_standardTyp_istEinfahrt();
    void konstruktor_ausfahrtTyp_wirdUebernommen();
    void typText_einfahrtUndAusfahrt();

    void oeffnen_schrankeZu_wirdOffenMitWinkel90();
    void schliessen_schrankeOffen_wirdZuMitWinkel0();
    void oeffnen_bereitsOffen_motorBewegtSichNichtErneut();
    void schliessen_bereitsZu_motorBewegtSichNicht();
    void motor_richtung_folgtLetzterBewegung();
    void motor_anzahlBewegungen_zaehltOeffnenUndSchliessen();

    void oeffnenAnfordern_mitFreigabe_oeffnet();
    void oeffnenAnfordern_ohneFreigabe_bleibtZu();
    void freigabeEntziehen_danachKeineOeffnung();
    void schliessen_setztFreigabeZurueck();
    void schliessenAnfordern_schliesstOffeneSchranke();
};

void TstSchranke::konstruktor_neueSchranke_istZuUndMotorStillstand()
{
    Schranke schranke;

    QVERIFY(!schranke.istOffen());
    QCOMPARE(schranke.getWinkel(), 0);
    QCOMPARE(schranke.getAnzahlBewegungen(), 0);
    QCOMPARE(schranke.getMotorRichtung(), MotorRichtung::Keine);
    QVERIFY(!schranke.hatFreigabe());
}

void TstSchranke::konstruktor_standardTyp_istEinfahrt()
{
    Schranke schranke;

    QCOMPARE(schranke.getTyp(), SchrankenTyp::Einfahrt);
}

void TstSchranke::konstruktor_ausfahrtTyp_wirdUebernommen()
{
    Schranke schranke(SchrankenTyp::Ausfahrt);

    QCOMPARE(schranke.getTyp(), SchrankenTyp::Ausfahrt);
}

void TstSchranke::typText_einfahrtUndAusfahrt()
{
    QCOMPARE(Schranke(SchrankenTyp::Einfahrt).getTypText(), std::string("Einfahrtsschranke"));
    QCOMPARE(Schranke(SchrankenTyp::Ausfahrt).getTypText(), std::string("Ausfahrtsschranke"));
}

void TstSchranke::oeffnen_schrankeZu_wirdOffenMitWinkel90()
{
    Schranke schranke;

    schranke.oeffnen();

    QVERIFY(schranke.istOffen());
    QCOMPARE(schranke.getWinkel(), 90);
}

void TstSchranke::schliessen_schrankeOffen_wirdZuMitWinkel0()
{
    Schranke schranke;
    schranke.oeffnen();

    schranke.schliessen();

    QVERIFY(!schranke.istOffen());
    QCOMPARE(schranke.getWinkel(), 0);
}

void TstSchranke::oeffnen_bereitsOffen_motorBewegtSichNichtErneut()
{
    Schranke schranke;
    schranke.oeffnen();

    schranke.oeffnen();

    QCOMPARE(schranke.getAnzahlBewegungen(), 1);
}

void TstSchranke::schliessen_bereitsZu_motorBewegtSichNicht()
{
    Schranke schranke;

    schranke.schliessen();

    QCOMPARE(schranke.getAnzahlBewegungen(), 0);
    QCOMPARE(schranke.getMotorRichtung(), MotorRichtung::Keine);
}

void TstSchranke::motor_richtung_folgtLetzterBewegung()
{
    Schranke schranke;

    schranke.oeffnen();
    QCOMPARE(schranke.getMotorRichtung(), MotorRichtung::Auf);
    QCOMPARE(schranke.getMotorText(), std::string("Stopp (zuletzt: auf)"));

    schranke.schliessen();
    QCOMPARE(schranke.getMotorRichtung(), MotorRichtung::Zu);
    QCOMPARE(schranke.getMotorText(), std::string("Stopp (zuletzt: zu)"));
}

void TstSchranke::motor_anzahlBewegungen_zaehltOeffnenUndSchliessen()
{
    Schranke schranke;

    schranke.oeffnen();
    schranke.schliessen();
    schranke.oeffnen();

    QCOMPARE(schranke.getAnzahlBewegungen(), 3);
}

void TstSchranke::oeffnenAnfordern_mitFreigabe_oeffnet()
{
    Schranke schranke;
    schranke.freigabeErteilen();

    QVERIFY(schranke.oeffnenAnfordern());
    QVERIFY(schranke.istOffen());
}

void TstSchranke::oeffnenAnfordern_ohneFreigabe_bleibtZu()
{
    Schranke schranke(SchrankenTyp::Ausfahrt);

    QTest::ignoreMessage(QtWarningMsg, "Ausfahrtsschranke: keine Freigabe, Schranke bleibt geschlossen.");
    QVERIFY(!schranke.oeffnenAnfordern());
    QVERIFY(!schranke.istOffen());
    QCOMPARE(schranke.getAnzahlBewegungen(), 0);
}

void TstSchranke::freigabeEntziehen_danachKeineOeffnung()
{
    Schranke schranke;
    schranke.freigabeErteilen();
    schranke.freigabeEntziehen();

    QTest::ignoreMessage(QtWarningMsg, "Einfahrtsschranke: keine Freigabe, Schranke bleibt geschlossen.");
    QVERIFY(!schranke.oeffnenAnfordern());
}

// eine Freigabe gilt nur fuer eine Durchfahrt
void TstSchranke::schliessen_setztFreigabeZurueck()
{
    Schranke schranke;
    schranke.freigabeErteilen();
    schranke.oeffnenAnfordern();

    schranke.schliessen();

    QVERIFY(!schranke.hatFreigabe());
}

void TstSchranke::schliessenAnfordern_schliesstOffeneSchranke()
{
    Schranke schranke;
    schranke.oeffnen();

    schranke.schliessenAnfordern();

    QVERIFY(!schranke.istOffen());
}

QTEST_APPLESS_MAIN(TstSchranke)
#include "tst_schranke.moc"
