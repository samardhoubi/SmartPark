#include <QtTest>

#include "naeherungssensor.h"
#include "praesenzsensor.h"
#include "schranke.h"

// Komponententests der einfachen Hardwareklassen: Schranke, NaeherungSensor, PraesenzSensor.
//
// Je Klasse der wichtigste Fall: Schranke oeffnen/schliessen, Schleife erkennt ein Fahrzeug,
// PraesenzSensor meldet ein Fahrzeug, Alarm (LED blinkt rot), statusUebermitteln() beider Sensoren.
class TstHardware : public QObject
{
    Q_OBJECT

private slots:
    void schranke_oeffnenUndSchliessen();

    void naeherungSensor_fahrzeugVorDerSchranke_erkannt();

    void praesenzSensor_fahrzeugSteht_signalWirdGesendet();
    void praesenzSensor_alarmAusloesenUndBeenden();
    void naeherungSensor_statusUebermitteln_fahrzeugErkannt();
    void praesenzSensor_statusUebermitteln_belegtLedRot();
};

void TstHardware::schranke_oeffnenUndSchliessen()
{
    Schranke schranke(SchrankenTyp::Ausfahrt);

    schranke.oeffnen();
    QVERIFY(schranke.istOffen());

    schranke.schliessen();
    QVERIFY(!schranke.istOffen());
}

void TstHardware::naeherungSensor_fahrzeugVorDerSchranke_erkannt()
{
    NaeherungSensor sensor("Einfahrt");
    sensor.setFahrzeugErkannt(true);

    QVERIFY(sensor.fahrzeugErkennen());
    QVERIFY(sensor.belegungErkennen());
}

void TstHardware::praesenzSensor_fahrzeugSteht_signalWirdGesendet()
{
    PraesenzSensor sensor(7, 0, "Reihe B");
    sensor.setIsPresent(true);

    QVERIFY(sensor.SignalUndInfosSenden());
}

void TstHardware::praesenzSensor_alarmAusloesenUndBeenden()
{
    PraesenzSensor sensor(7, 0, "Reihe B");

    QTest::ignoreMessage(QtWarningMsg, "Stellplatz 7: Alarm - Fahrzeug steht auf einem fremden Stellplatz.");
    sensor.alarmAusloesen();
    QVERIFY(sensor.istAlarmAktiv());
    QCOMPARE(sensor.getLEDFarbe(), LEDFarbe::Rot);
    QVERIFY(sensor.LEDBlinkt());

    sensor.alarmBeenden();
    QVERIFY(!sensor.istAlarmAktiv());
    QVERIFY(!sensor.LEDBlinkt());
}

void TstHardware::naeherungSensor_statusUebermitteln_fahrzeugErkannt()
{
    NaeherungSensor sensor("Einfahrt");
    sensor.setFahrzeugErkannt(true);

    QCOMPARE(sensor.statusUebermitteln(), std::string("Naeherungssensor Einfahrt: Fahrzeug erkannt"));
}

void TstHardware::praesenzSensor_statusUebermitteln_belegtLedRot()
{
    PraesenzSensor sensor(7, 0, "Reihe B");
    sensor.setIsPresent(true);
    sensor.LEDLeuchtet(LEDFarbe::Rot);

    QCOMPARE(sensor.statusUebermitteln(), std::string("Stellplatz 7 (Ebene 0, Reihe B): belegt, LED rot"));
}

QTEST_APPLESS_MAIN(TstHardware)
#include "tst_hardware.moc"
