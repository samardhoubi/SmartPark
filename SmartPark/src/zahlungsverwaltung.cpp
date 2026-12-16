#include "zahlungsverwaltung.h"

#include <QDebug>

#include <algorithm>

ZahlungsVerwaltung::ZahlungsVerwaltung()
    : zahlungen_{}
{
}

ZahlungsErgebnis ZahlungsVerwaltung::zahlungspruefungDurchfuehren(Zahlung& zahlung, KalenderMonat heute)
{
    const ZahlungsErgebnis ergebnis = zahlung.zahlungspruefung(heute);
    if (ergebnis != ZahlungsErgebnis::Erfolgreich) {
        zahlung.zahlungAblehnen();
        zahlungen_.push_back(zahlung);
        qWarning("Zahlung abgelehnt: %s.", Zahlung::ergebnisText(ergebnis).c_str());
    }
    return ergebnis;
}

void ZahlungsVerwaltung::zahlungsfreigabeDurchfuehren(Zahlung& zahlung)
{
    zahlung.zahlungsbestaetigung();
    zahlungen_.push_back(zahlung);
    qInfo("Zahlung ueber %.2f EUR per %s bestaetigt.", zahlung.getBetrag(),
          Zahlung::methodeText(zahlung.getZahlungsmethode()).c_str());
}

double ZahlungsVerwaltung::getUmsatz() const
{
    double umsatz = 0.0;
    for (const Zahlung& zahlung : zahlungen_) {
        if (zahlung.getStatus() == ZahlungsStatus::Bestaetigt) {
            umsatz += zahlung.getBetrag();
        }
    }
    return umsatz;
}

int ZahlungsVerwaltung::getAnzahlAbgelehnt() const
{
    return static_cast<int>(std::count_if(zahlungen_.begin(), zahlungen_.end(),
                                          [](const Zahlung& zahlung) {
                                              return zahlung.getStatus() == ZahlungsStatus::Abgelehnt;
                                          }));
}
