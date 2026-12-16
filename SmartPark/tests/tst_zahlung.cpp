#include <QtTest>

#include "zahlung.h"


// Komponententest der Klasse Zahlung (Kartenpruefung).
//
// Black-Box: Aequivalenzklassen und Grenzwerte, Pruefdatum heute = 12/2026
//
// Ablaufdatum (Karte gilt bis zum Ende des Ablaufmonats):
//   gAEK1: Ablauf im aktuellen Monat           12/2026 -> gueltig (Grenze)
//   uAEK1: Ablauf im Vormonat                  11/2026 -> Karte ungueltig (Grenze)
//   uAEK2: Monat > 12                          13/2027 -> Karte ungueltig (Grenze)
//
// Kartennummer (13..19 Ziffern, Luhn-Pruefziffer):
//   gAEK2: 13 Ziffern, Luhn korrekt (untere Grenze)
//   uAEK3: 12 Ziffern (Luhn korrekt, aber zu kurz)
//   uAEK4: Pruefziffer falsch
//
// Deckung:
//   gAEK3: Deckung == Betrag (Grenze)    -> erfolgreich
//   uAEK5: Deckung < Betrag              -> Deckung nicht ausreichend
class TstZahlung : public QObject
{
    Q_OBJECT

private slots:
    void zahlungspruefung_ablaufImAktuellenMonat_erfolgreich();
    void zahlungspruefung_ablaufImVormonat_karteUngueltig();
    void zahlungspruefung_monat13_karteUngueltig();

    void kartennummerGueltig_13Ziffern_true();
    void kartennummerGueltig_12Ziffern_false();
    void kartennummerGueltig_falschePruefziffer_false();

    void zahlungspruefung_deckungGleichBetrag_erfolgreich();
    void zahlungspruefung_deckungKleinerBetrag_deckungNichtAusreichend();


private:
    static const KalenderMonat HEUTE;
    static Karte karte(int monat, int jahr);
};

const KalenderMonat TstZahlung::HEUTE = {2026, 12};

Karte TstZahlung::karte(int monat, int jahr)
{
    return Karte{"4111 1111 1111 1111", monat, jahr, 100.0};
}

void TstZahlung::zahlungspruefung_ablaufImAktuellenMonat_erfolgreich()
{
    const Zahlung zahlung(6.0, Zahlungsmethode::Kreditkarte, karte(12, 2026));

    QCOMPARE(zahlung.zahlungspruefung(HEUTE), ZahlungsErgebnis::Erfolgreich);
}

void TstZahlung::zahlungspruefung_ablaufImVormonat_karteUngueltig()
{
    const Zahlung zahlung(6.0, Zahlungsmethode::Kreditkarte, karte(11, 2026));

    QCOMPARE(zahlung.zahlungspruefung(HEUTE), ZahlungsErgebnis::KarteUngueltig);
}

void TstZahlung::zahlungspruefung_monat13_karteUngueltig()
{
    const Zahlung zahlung(6.0, Zahlungsmethode::Kreditkarte, karte(13, 2027));

    QCOMPARE(zahlung.zahlungspruefung(HEUTE), ZahlungsErgebnis::KarteUngueltig);
}

void TstZahlung::kartennummerGueltig_13Ziffern_true()
{
    QVERIFY(Zahlung::kartennummerGueltig("4222222222222"));
}

void TstZahlung::kartennummerGueltig_12Ziffern_false()
{
    QVERIFY(!Zahlung::kartennummerGueltig("422222222222"));
}

void TstZahlung::kartennummerGueltig_falschePruefziffer_false()
{
    QVERIFY(!Zahlung::kartennummerGueltig("4111 1111 1111 1112"));
}

void TstZahlung::zahlungspruefung_deckungGleichBetrag_erfolgreich()
{
    const Zahlung zahlung(6.0, Zahlungsmethode::NFC, Karte{"5555 5555 5555 4444", 12, 2030, 6.0});

    QCOMPARE(zahlung.zahlungspruefung(HEUTE), ZahlungsErgebnis::Erfolgreich);
}

void TstZahlung::zahlungspruefung_deckungKleinerBetrag_deckungNichtAusreichend()
{
    const Zahlung zahlung(6.0, Zahlungsmethode::NFC, Karte{"5555 5555 5555 4444", 12, 2030, 5.99});

    QCOMPARE(zahlung.zahlungspruefung(HEUTE), ZahlungsErgebnis::DeckungNichtAusreichend);
}

QTEST_APPLESS_MAIN(TstZahlung)
#include "tst_zahlung.moc"
