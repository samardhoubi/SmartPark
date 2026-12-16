#include <QtTest>

#include "kamera.h"

#include <stdexcept>
#include <string>

// Komponententest der Klasse Kamera (Kennzeichenerkennung).
//
// Black-Box: Aequivalenzklassen fuer die Lesbarkeit des Kennzeichens.
// Akzeptiert wird, was auf dem Schild steht (jedes Land, jedes Format);
// nicht lesbar = kein einziger Buchstabe und keine Ziffer erkennbar.
//   gAEK1: Kennzeichen aus jedem Land             "AB-123-CD" (deutsch und auslaendisch
//          laufen durch denselben Code - eine AEK, ein Vertreter)
//   gAEK2: ein einziges Zeichen (Grenze)          "X"
//   uAEK1: leer                                    ""
//   uAEK2: nur Sonderzeichen (verschmutzt)         "???"
//
// kennzeichenErkennen(): Fahrzeug im Bild, kein Fahrzeug, Kennzeichen nicht lesbar.
class TstKamera : public QObject
{
    Q_OBJECT

private slots:
    void kennzeichenLesbar_franzoesisch_true();
    void kennzeichenLesbar_einZeichen_true();
    void kennzeichenLesbar_leer_false();
    void kennzeichenLesbar_nurSonderzeichen_false();

    void kennzeichenErkennen_fahrzeugImBild_liefertKennzeichen();
    void kennzeichenErkennen_keinFahrzeug_wirftException();
    void kennzeichenErkennen_nichtLesbar_wirftException();
};

void TstKamera::kennzeichenLesbar_franzoesisch_true()
{
    QVERIFY(Kamera::kennzeichenLesbar("AB-123-CD"));
}

void TstKamera::kennzeichenLesbar_einZeichen_true()
{
    QVERIFY(Kamera::kennzeichenLesbar("X"));
}

void TstKamera::kennzeichenLesbar_leer_false()
{
    QVERIFY(!Kamera::kennzeichenLesbar(""));
}

void TstKamera::kennzeichenLesbar_nurSonderzeichen_false()
{
    QVERIFY(!Kamera::kennzeichenLesbar("???"));
}

void TstKamera::kennzeichenErkennen_fahrzeugImBild_liefertKennzeichen()
{
    Kamera kamera("Einfahrt");
    kamera.fahrzeugErfassen("B-AB 1234");

    QCOMPARE(kamera.kennzeichenErkennen(), std::string("B-AB 1234"));
}

void TstKamera::kennzeichenErkennen_keinFahrzeug_wirftException()
{
    const Kamera kamera("Einfahrt");

    QVERIFY_THROWS_EXCEPTION(std::runtime_error, kamera.kennzeichenErkennen());
}

void TstKamera::kennzeichenErkennen_nichtLesbar_wirftException()
{
    Kamera kamera("Einfahrt");
    kamera.fahrzeugErfassen("???");

    QVERIFY_THROWS_EXCEPTION(std::runtime_error, kamera.kennzeichenErkennen());
}

QTEST_APPLESS_MAIN(TstKamera)
#include "tst_kamera.moc"
