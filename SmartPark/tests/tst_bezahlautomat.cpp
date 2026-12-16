#include <QtTest>

#include "bezahlautomat.h"
#include "schranke.h"
#include "zahlungsverwaltung.h"

#include <chrono>
#include <stdexcept>
#include <memory>

// Komponententest der Klasse Bezahlautomat.
//
// Black-Box: Grenzwertanalyse fuer die Parkgebuehr
// Tarif: 2,00 EUR je angefangene Stunde, hoechstens 20,00 EUR je angefangene 24 Stunden
//   Parkdauer        | angef. Std. | Gebuehr
//   0 s              | 1           | 2,00   (Mindestgebuehr)
//   60 min           | 1           | 2,00   (Grenze)
//   60 min + 1 s     | 2           | 4,00   (Grenze)
//   11 h             | 11          | 20,00  (Tageshoechstsatz greift)
//   24 h + 1 s       | 25          | 22,00  (zweiter Tag beginnt)
//
// Anwendungsfallbasiert: UC #9 Bezahlen (erfolgreich, abgelehnt)
class TstBezahlautomat : public QObject
{
    Q_OBJECT

private slots:
    void init();
    void cleanup();

    void parkgebuehr_nullSekunden_mindestgebuehr();
    void parkgebuehr_genauEineStunde_eineStunde();
    void parkgebuehr_eineStundeUndEineSekunde_zweiStunden();
    void parkgebuehr_elfStunden_tageshoechstsatz();
    void parkgebuehr_24StundenUndEineSekunde_zweiterTag();

    void kartenzahlung_gueltigeKarte_erfolgreichUndVerbucht();
    void kartenzahlung_ungueltigeKarte_abgelehntUndVerbucht();

private:
    using Zeitpunkt = std::chrono::system_clock::time_point;

    std::unique_ptr<ZahlungsVerwaltung> verwaltung_;
    std::unique_ptr<Schranke> schranke_;
    std::unique_ptr<Bezahlautomat> automat_;
    Zeitpunkt einfahrt_;

    static const KalenderMonat HEUTE;
};

const KalenderMonat TstBezahlautomat::HEUTE = {2026, 12};

void TstBezahlautomat::init()
{
    verwaltung_ = std::make_unique<ZahlungsVerwaltung>();
    schranke_ = std::make_unique<Schranke>(SchrankenTyp::Ausfahrt);
    automat_ = std::make_unique<Bezahlautomat>(*verwaltung_, *schranke_);
    einfahrt_ = std::chrono::system_clock::now();
}

void TstBezahlautomat::cleanup()
{
    automat_.reset();
    schranke_.reset();
    verwaltung_.reset();
}

void TstBezahlautomat::parkgebuehr_nullSekunden_mindestgebuehr()
{
    QCOMPARE(Bezahlautomat::parkgebuehrBerechnen(einfahrt_, einfahrt_), 2.0);
}

void TstBezahlautomat::parkgebuehr_genauEineStunde_eineStunde()
{
    const Zeitpunkt ausfahrt = einfahrt_ + std::chrono::minutes(60);

    QCOMPARE(Bezahlautomat::angefangeneStunden(einfahrt_, ausfahrt), 1);
    QCOMPARE(Bezahlautomat::parkgebuehrBerechnen(einfahrt_, ausfahrt), 2.0);
}

void TstBezahlautomat::parkgebuehr_eineStundeUndEineSekunde_zweiStunden()
{
    const Zeitpunkt ausfahrt = einfahrt_ + std::chrono::minutes(60) + std::chrono::seconds(1);

    QCOMPARE(Bezahlautomat::angefangeneStunden(einfahrt_, ausfahrt), 2);
    QCOMPARE(Bezahlautomat::parkgebuehrBerechnen(einfahrt_, ausfahrt), 4.0);
}

void TstBezahlautomat::parkgebuehr_elfStunden_tageshoechstsatz()
{
    QCOMPARE(Bezahlautomat::parkgebuehrBerechnen(einfahrt_, einfahrt_ + std::chrono::hours(11)), 20.0);
}

void TstBezahlautomat::parkgebuehr_24StundenUndEineSekunde_zweiterTag()
{
    const Zeitpunkt ausfahrt = einfahrt_ + std::chrono::hours(24) + std::chrono::seconds(1);

    QCOMPARE(Bezahlautomat::parkgebuehrBerechnen(einfahrt_, ausfahrt), 22.0);
}

void TstBezahlautomat::kartenzahlung_gueltigeKarte_erfolgreichUndVerbucht()
{
    Zahlung zahlung(6.0, Zahlungsmethode::NFC, Karte{"5555 5555 5555 4444", 12, 2030, 100.0});

    QCOMPARE(automat_->kartenzahlungNFCVerarbeiten(zahlung, HEUTE), ZahlungsErgebnis::Erfolgreich);
    QCOMPARE(zahlung.getStatus(), ZahlungsStatus::Bestaetigt);
    QCOMPARE(verwaltung_->getUmsatz(), 6.0);
}

void TstBezahlautomat::kartenzahlung_ungueltigeKarte_abgelehntUndVerbucht()
{
    Zahlung zahlung(6.0, Zahlungsmethode::Kreditkarte, Karte{"4111 1111 1111 1111", 11, 2026, 100.0});

    QTest::ignoreMessage(QtWarningMsg, "Zahlung abgelehnt: Karte ungueltig.");
    QCOMPARE(automat_->kartenzahlungNFCVerarbeiten(zahlung, HEUTE), ZahlungsErgebnis::KarteUngueltig);
    QCOMPARE(zahlung.getStatus(), ZahlungsStatus::Abgelehnt);
    QCOMPARE(verwaltung_->getAnzahlAbgelehnt(), 1);
    QCOMPARE(verwaltung_->getUmsatz(), 0.0);
    QVERIFY(!schranke_->istOffen());
}

QTEST_APPLESS_MAIN(TstBezahlautomat)
#include "tst_bezahlautomat.moc"
