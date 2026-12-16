#include <QtTest>

#include "parkplatzverwaltung.h"

#include <memory>
#include <stdexcept>
#include <string>

// Komponententest der Klasse ParkplatzVerwaltung (Reservierung und Belegung).
//
// White-Box: Entscheidungsueberdeckung fuer stellplatzBelegen()
//   E1: if (status == Belegt)                   Platz schon belegt?
//   E2: if (reserviert_fuer == kennzeichen)     eigener Platz?
//   E3: hatReservierung(kennzeichen) ? ... : ...  anderswo reserviert?
//
//   Testfall | E1 | E2 | E3 | Erwartung
//   TF1      | T  | -  | -  | std::logic_error
//   TF2      | F  | T  | -  | Korrekt
//   TF3      | F  | F  | T  | FalscherStellplatz
//   TF4      | F  | F  | F  | OhneReservierung
//
// Black-Box: Grenzwerte der Stellplatznummer (0 | 1 und 48 | 49)
//
// Black-Box: stellplatzZuweisen() mit Wunschstellplatz
//   gAEK: Wunschplatz frei                -> genau dieser Platz wird reserviert
//   uAEK: Wunschplatz schon reserviert    -> std::logic_error
//
// stellplatzStatusZeigen(): der interessanteste Zustand - fremdes Fahrzeug auf reserviertem Platz
class TstParkplatzVerwaltung : public QObject
{
    Q_OBJECT

private slots:
    void init();
    void cleanup();

    void stellplatzZuweisen_reserviertKleinsteFreieNummer();
    void stellplatzZuweisen_allesBelegt_wirftException();
    void stellplatzZuweisen_wunschplatzFrei_reserviertWunschplatz();
    void stellplatzZuweisen_wunschplatzReserviert_wirftException();
    void stellplatzStatusZeigen_belegtVonFremdemFahrzeug();

    void stellplatzBelegen_TF1_bereitsBelegt_wirftException();
    void stellplatzBelegen_TF2_eigenerStellplatz_korrekt();
    void stellplatzBelegen_TF3_fremderStellplatz_falscherStellplatz();
    void stellplatzBelegen_TF4_ohneReservierung_ohneReservierung();

    void stellplatzVerlassen_falschesFahrzeug_reservierungBleibt();

    void getStatus_grenzwerte1und48_gueltig();
    void getStatus_grenzwert0_wirftException();
    void getStatus_grenzwert49_wirftException();

private:
    static constexpr int ANZAHL = 48;
    std::unique_ptr<ParkplatzVerwaltung> verwaltung_;
};

void TstParkplatzVerwaltung::init()
{
    verwaltung_ = std::make_unique<ParkplatzVerwaltung>(ANZAHL);
}

void TstParkplatzVerwaltung::cleanup()
{
    verwaltung_.reset();
}

void TstParkplatzVerwaltung::stellplatzZuweisen_reserviertKleinsteFreieNummer()
{
    QCOMPARE(verwaltung_->stellplatzZuweisen("B-AB 1"), 1);
    QCOMPARE(verwaltung_->getStatus(1), StellplatzStatus::Reserviert);
    QCOMPARE(verwaltung_->getReserviertFuer(1), std::string("B-AB 1"));
    QCOMPARE(verwaltung_->getAnzahlFreie(), ANZAHL - 1);
}

void TstParkplatzVerwaltung::stellplatzZuweisen_allesBelegt_wirftException()
{
    for (int nummer = 1; nummer <= ANZAHL; ++nummer) {
        verwaltung_->stellplatzZuweisen("M-X " + std::to_string(nummer));
    }

    QVERIFY_THROWS_EXCEPTION(std::runtime_error, verwaltung_->stellplatzZuweisen("M-X 99"));
}

void TstParkplatzVerwaltung::stellplatzZuweisen_wunschplatzFrei_reserviertWunschplatz()
{
    QCOMPARE(verwaltung_->stellplatzZuweisen("B-AB 1", 7), 7);
    QCOMPARE(verwaltung_->getStatus(7), StellplatzStatus::Reserviert);
    QCOMPARE(verwaltung_->getStatus(1), StellplatzStatus::Frei);
    QCOMPARE(verwaltung_->getAnzahlFreie(), ANZAHL - 1);
}

void TstParkplatzVerwaltung::stellplatzZuweisen_wunschplatzReserviert_wirftException()
{
    verwaltung_->stellplatzZuweisen("B-AB 1", 7);

    QVERIFY_THROWS_EXCEPTION(std::logic_error, verwaltung_->stellplatzZuweisen("B-AB 2", 7));
    QCOMPARE(verwaltung_->getReserviertFuer(7), std::string("B-AB 1"));
}

void TstParkplatzVerwaltung::stellplatzBelegen_TF1_bereitsBelegt_wirftException()
{
    verwaltung_->stellplatzBelegen(5, "B-AB 1");

    QVERIFY_THROWS_EXCEPTION(std::logic_error, verwaltung_->stellplatzBelegen(5, "B-AB 2"));
}

void TstParkplatzVerwaltung::stellplatzBelegen_TF2_eigenerStellplatz_korrekt()
{
    const int stellplatz = verwaltung_->stellplatzZuweisen("B-AB 1");

    QCOMPARE(verwaltung_->stellplatzBelegen(stellplatz, "B-AB 1"), ParkErgebnis::Korrekt);
    QCOMPARE(verwaltung_->getStatus(stellplatz), StellplatzStatus::Belegt);
    QCOMPARE(verwaltung_->getGeparktesKennzeichen(stellplatz), std::string("B-AB 1"));
}

void TstParkplatzVerwaltung::stellplatzBelegen_TF3_fremderStellplatz_falscherStellplatz()
{
    verwaltung_->stellplatzZuweisen("B-AB 1");

    QCOMPARE(verwaltung_->stellplatzBelegen(5, "B-AB 1"), ParkErgebnis::FalscherStellplatz);
    QCOMPARE(verwaltung_->getStatus(1), StellplatzStatus::Reserviert);
}

void TstParkplatzVerwaltung::stellplatzBelegen_TF4_ohneReservierung_ohneReservierung()
{
    QCOMPARE(verwaltung_->stellplatzBelegen(5, "B-AB 1"), ParkErgebnis::OhneReservierung);
}

// Ein fremdes Fahrzeug stand auf Stellplatz 1 (reserviert fuer B-AB 1) und faehrt weg:
// die Reservierung fuer B-AB 1 muss erhalten bleiben.
void TstParkplatzVerwaltung::stellplatzVerlassen_falschesFahrzeug_reservierungBleibt()
{
    verwaltung_->stellplatzZuweisen("B-AB 1");
    verwaltung_->stellplatzBelegen(1, "B-ZZ 9");

    verwaltung_->stellplatzVerlassen(1);

    QCOMPARE(verwaltung_->getStatus(1), StellplatzStatus::Reserviert);
    QCOMPARE(verwaltung_->getReserviertFuer(1), std::string("B-AB 1"));
}

void TstParkplatzVerwaltung::getStatus_grenzwerte1und48_gueltig()
{
    QCOMPARE(verwaltung_->getStatus(1), StellplatzStatus::Frei);
    QCOMPARE(verwaltung_->getStatus(ANZAHL), StellplatzStatus::Frei);
}

void TstParkplatzVerwaltung::getStatus_grenzwert0_wirftException()
{
    QVERIFY_THROWS_EXCEPTION(std::out_of_range, verwaltung_->getStatus(0));
}

void TstParkplatzVerwaltung::getStatus_grenzwert49_wirftException()
{
    QVERIFY_THROWS_EXCEPTION(std::out_of_range, verwaltung_->getStatus(ANZAHL + 1));
}

void TstParkplatzVerwaltung::stellplatzStatusZeigen_belegtVonFremdemFahrzeug()
{
    verwaltung_->stellplatzZuweisen("B-AB 1");
    verwaltung_->stellplatzBelegen(1, "HH-X 7");

    QCOMPARE(verwaltung_->stellplatzStatusZeigen(1),
             std::string("Stellplatz 1: belegt von HH-X 7, reserviert fuer B-AB 1"));
}

QTEST_APPLESS_MAIN(TstParkplatzVerwaltung)
#include "tst_parkplatzverwaltung.moc"
