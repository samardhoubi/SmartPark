#include <QtTest>
#include <QTemporaryDir>

#include "berichtverwaltung.h"

#include <memory>
#include <string>

// Komponententest der Klassen BerichtVerwaltung und Bericht (UC #10, #11).
class TstBerichtVerwaltung : public QObject
{
    Q_OBJECT

private slots:
    void init();
    void cleanup();

    void berichtErstellen_berichtInDerListe();
    void berichtSpeichern_dateiEnthaeltBericht();
    void berichtSpeichern_zweimal_keineDoppeltenEintraege();
    void berichtAbrufen_keineDatei_leererText();

private:
    std::unique_ptr<BerichtVerwaltung> verwaltung_;
    std::unique_ptr<QTemporaryDir> ordner_;

    std::string pfad(const char* datei) const;
    static int anzahl(const std::string& text, const std::string& teil);
};

void TstBerichtVerwaltung::init()
{
    verwaltung_ = std::make_unique<BerichtVerwaltung>();
    ordner_ = std::make_unique<QTemporaryDir>();
}

void TstBerichtVerwaltung::cleanup()
{
    verwaltung_.reset();
    ordner_.reset();
}

std::string TstBerichtVerwaltung::pfad(const char* datei) const
{
    return ordner_->filePath(datei).toStdString();
}

int TstBerichtVerwaltung::anzahl(const std::string& text, const std::string& teil)
{
    int treffer = 0;
    for (std::size_t position = text.find(teil); position != std::string::npos;
         position = text.find(teil, position + 1)) {
        ++treffer;
    }
    return treffer;
}

void TstBerichtVerwaltung::berichtErstellen_berichtInDerListe()
{
    verwaltung_->BerichtErstellen("12.12.2026 10:00", "Falschparker", "Stellplatz 5 statt 1");

    QCOMPARE(verwaltung_->getBerichte().size(), std::size_t(1));
    QCOMPARE(verwaltung_->getAnzahlUngespeichert(), std::size_t(1));
}

void TstBerichtVerwaltung::berichtSpeichern_dateiEnthaeltBericht()
{
    QVERIFY(ordner_->isValid());
    verwaltung_->BerichtErstellen("12.12.2026 10:00", "Falschparker", "Stellplatz 5 statt 1");

    QVERIFY(verwaltung_->BerichtSpeichern(pfad("berichte.txt")));

    QVERIFY(verwaltung_->BerichtAbrufen(pfad("berichte.txt")).find("Falschparker") != std::string::npos);
    QCOMPARE(verwaltung_->getAnzahlUngespeichert(), std::size_t(0));
}

void TstBerichtVerwaltung::berichtSpeichern_zweimal_keineDoppeltenEintraege()
{
    QVERIFY(ordner_->isValid());
    verwaltung_->BerichtErstellen("12.12.2026 10:00", "Falschparker", "Stellplatz 5 statt 1");
    verwaltung_->BerichtSpeichern(pfad("berichte.txt"));
    verwaltung_->BerichtErstellen("12.12.2026 11:00", "Zahlung abgelehnt", "Karte abgelaufen");

    verwaltung_->BerichtSpeichern(pfad("berichte.txt"));

    const std::string inhalt = verwaltung_->BerichtAbrufen(pfad("berichte.txt"));
    QCOMPARE(anzahl(inhalt, "Fehlertyp:"), 2);
}

void TstBerichtVerwaltung::berichtAbrufen_keineDatei_leererText()
{
    QVERIFY(ordner_->isValid());

    QVERIFY(verwaltung_->BerichtAbrufen(pfad("gibtEsNicht.txt")).empty());
}

QTEST_APPLESS_MAIN(TstBerichtVerwaltung)
#include "tst_berichtverwaltung.moc"
