#include <QtTest>

#include "naeherungssensor.h"
#include "praesenzsensor.h"
#include "schranke.h"

// Komponententest der Klassen PraesenzSensor und NaeherungSensor.
// Black-Box (anwendungsfallbasiert):
//   Sequenzdiagramm "Fahrzeug parkt":          PraesenzSensor meldet Belegung an den Empfaenger
//   Sequenzdiagramm "Fahrzeug hereingelassen": NaeherungSensor steuert die Schranke
//   Fehlerfall: Sensor ausgefallen -> keine Erkennung, keine Meldung
class TstSensor : public QObject
{
    Q_OBJECT

private slots:
    // PraesenzSensor
    void praesenz_neuerSensor_istBereitUndFrei();
    void praesenz_typ_istPraesenz();
    void praesenz_fahrzeugVorhanden_erkenntBelegung();
    void praesenz_fahrzeugWeg_erkenntFrei();
    void praesenz_statusUebermitteln_rufEmpfaengerMitStellplatzUndBelegung();
    void praesenz_statusUebermitteln_zaehltMeldungen();
    void praesenz_ausgefallen_erkenntNichts();
    void praesenz_ausgefallen_sendetNichts();

    // NaeherungSensor
    void naeherung_neuerSensor_istEinfahrtUndBereit();
    void naeherung_ausfahrtTyp_wirdUebernommen();
    void naeherung_fahrzeugErkennen_spiegeltMessung();
    void naeherung_belegungErkennen_entsprichtFahrzeugErkennen();
    void naeherung_fahrzeugMitFreigabe_oeffnetSchranke();
    void naeherung_fahrzeugOhneFreigabe_schrankeBleibtZu();
    void naeherung_fahrzeugDurchgefahren_schliesstSchranke();
    void naeherung_ohneSchranke_keinAbsturz();
    void naeherung_ausgefallen_schrankeBleibtUnveraendert();
};

// ---------------- PraesenzSensor ----------------

void TstSensor::praesenz_neuerSensor_istBereitUndFrei()
{
    PraesenzSensor sensor(5);

    QVERIFY(sensor.getStatus());
    QCOMPARE(sensor.getStellplatz(), 5);
    QVERIFY(!sensor.belegungErkennen());
}

void TstSensor::praesenz_typ_istPraesenz()
{
    PraesenzSensor sensor;

    QCOMPARE(sensor.getTyp(), SensorTyp::Praesenz);
    QCOMPARE(sensor.getTypText(), std::string("Praesenzsensor"));
}

void TstSensor::praesenz_fahrzeugVorhanden_erkenntBelegung()
{
    PraesenzSensor sensor(1);
    sensor.setFahrzeugVorhanden(true);

    QVERIFY(sensor.belegungErkennen());
}

void TstSensor::praesenz_fahrzeugWeg_erkenntFrei()
{
    PraesenzSensor sensor(1);
    sensor.setFahrzeugVorhanden(true);
    sensor.setFahrzeugVorhanden(false);

    QVERIFY(!sensor.belegungErkennen());
}

void TstSensor::praesenz_statusUebermitteln_rufEmpfaengerMitStellplatzUndBelegung()
{
    PraesenzSensor sensor(7);
    int empfangener_stellplatz = -1;
    bool empfangene_belegung = false;
    sensor.setEmpfaenger([&](int stellplatz, bool belegt) {
        empfangener_stellplatz = stellplatz;
        empfangene_belegung = belegt;
    });

    sensor.setFahrzeugVorhanden(true);
    sensor.statusUebermitteln();

    QCOMPARE(empfangener_stellplatz, 7);
    QVERIFY(empfangene_belegung);
}

void TstSensor::praesenz_statusUebermitteln_zaehltMeldungen()
{
    PraesenzSensor sensor(2);
    QCOMPARE(sensor.getAnzahlMeldungen(), 0);

    sensor.statusUebermitteln();
    sensor.statusUebermitteln();

    QCOMPARE(sensor.getAnzahlMeldungen(), 2);
}

void TstSensor::praesenz_ausgefallen_erkenntNichts()
{
    PraesenzSensor sensor(3);
    sensor.setFahrzeugVorhanden(true);
    sensor.setStatus(false);

    QTest::ignoreMessage(QtWarningMsg, "Praesenzsensor (Stellplatz 3) ist nicht verfuegbar.");
    QVERIFY(!sensor.belegungErkennen());
}

void TstSensor::praesenz_ausgefallen_sendetNichts()
{
    PraesenzSensor sensor(3);
    bool aufgerufen = false;
    sensor.setEmpfaenger([&](int, bool) { aufgerufen = true; });
    sensor.setFahrzeugVorhanden(true);
    sensor.setStatus(false);

    QTest::ignoreMessage(QtWarningMsg, "Praesenzsensor (Stellplatz 3) ist nicht verfuegbar.");
    sensor.statusUebermitteln();

    QVERIFY(!aufgerufen);
    QCOMPARE(sensor.getAnzahlMeldungen(), 0);
}

// ---------------- NaeherungSensor ----------------

void TstSensor::naeherung_neuerSensor_istEinfahrtUndBereit()
{
    NaeherungSensor sensor;

    QVERIFY(sensor.getStatus());
    QCOMPARE(sensor.getTyp(), SensorTyp::NaeherungEinfahrt);
    QVERIFY(!sensor.fahrzeugErkennen());
}

void TstSensor::naeherung_ausfahrtTyp_wirdUebernommen()
{
    NaeherungSensor sensor(SensorTyp::NaeherungAusfahrt);

    QCOMPARE(sensor.getTyp(), SensorTyp::NaeherungAusfahrt);
    QCOMPARE(sensor.getTypText(), std::string("Naeherungssensor (Ausfahrt)"));
}

void TstSensor::naeherung_fahrzeugErkennen_spiegeltMessung()
{
    NaeherungSensor sensor;

    sensor.setFahrzeugVorhanden(true);
    QVERIFY(sensor.fahrzeugErkennen());

    sensor.setFahrzeugVorhanden(false);
    QVERIFY(!sensor.fahrzeugErkennen());
}

void TstSensor::naeherung_belegungErkennen_entsprichtFahrzeugErkennen()
{
    NaeherungSensor sensor;
    sensor.setFahrzeugVorhanden(true);

    QCOMPARE(sensor.belegungErkennen(), sensor.fahrzeugErkennen());
}

// Sequenzdiagramm "Fahrzeug hereingelassen", Schritt 1: Fahrzeug erkannt -> Schranke oeffnet
void TstSensor::naeherung_fahrzeugMitFreigabe_oeffnetSchranke()
{
    Schranke schranke(SchrankenTyp::Einfahrt);
    NaeherungSensor sensor(SensorTyp::NaeherungEinfahrt);
    sensor.setSchranke(&schranke);
    schranke.freigabeErteilen();

    sensor.setFahrzeugVorhanden(true);
    sensor.statusUebermitteln();

    QVERIFY(schranke.istOffen());
}

// Fehlerfall: ohne gueltige Freigabe bleibt die Schranke geschlossen
void TstSensor::naeherung_fahrzeugOhneFreigabe_schrankeBleibtZu()
{
    Schranke schranke(SchrankenTyp::Einfahrt);
    NaeherungSensor sensor;
    sensor.setSchranke(&schranke);

    sensor.setFahrzeugVorhanden(true);
    QTest::ignoreMessage(QtWarningMsg, "Einfahrtsschranke: keine Freigabe, Schranke bleibt geschlossen.");
    sensor.statusUebermitteln();

    QVERIFY(!schranke.istOffen());
}

// Sequenzdiagramm "Fahrzeug hereingelassen", Schritt 2: Fahrzeug durch -> Schranke schliesst
void TstSensor::naeherung_fahrzeugDurchgefahren_schliesstSchranke()
{
    Schranke schranke(SchrankenTyp::Einfahrt);
    NaeherungSensor sensor;
    sensor.setSchranke(&schranke);
    schranke.freigabeErteilen();

    sensor.setFahrzeugVorhanden(true);
    sensor.statusUebermitteln();
    QVERIFY(schranke.istOffen());

    sensor.setFahrzeugVorhanden(false);
    sensor.statusUebermitteln();
    QVERIFY(!schranke.istOffen());
}

void TstSensor::naeherung_ohneSchranke_keinAbsturz()
{
    NaeherungSensor sensor;
    sensor.setFahrzeugVorhanden(true);

    sensor.statusUebermitteln();

    QCOMPARE(sensor.getAnzahlMeldungen(), 1);
}

void TstSensor::naeherung_ausgefallen_schrankeBleibtUnveraendert()
{
    Schranke schranke(SchrankenTyp::Ausfahrt);
    NaeherungSensor sensor(SensorTyp::NaeherungAusfahrt);
    sensor.setSchranke(&schranke);
    schranke.freigabeErteilen();
    sensor.setFahrzeugVorhanden(true);
    sensor.setStatus(false);

    QTest::ignoreMessage(QtWarningMsg, "Naeherungssensor (Ausfahrt) ist nicht verfuegbar.");
    sensor.statusUebermitteln();

    QVERIFY(!schranke.istOffen());
    QCOMPARE(sensor.getAnzahlMeldungen(), 0);
}

QTEST_APPLESS_MAIN(TstSensor)
#include "tst_sensor.moc"
