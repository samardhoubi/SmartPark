#include "bezahlautomat.h"
#include "schranke.h"
#include "zahlungsverwaltung.h"

#include <QDebug>

#include <algorithm>
#include <stdexcept>

namespace {
const int STUNDEN_PRO_TAG = 24;
const long long SEKUNDEN_PRO_STUNDE = 3600;
}

Bezahlautomat::Bezahlautomat(ZahlungsVerwaltung& zahlungs_verwaltung, Schranke& ausfahrt_schranke)
    : standort_("Ausfahrt"),
      status_(true),
      zahlungs_verwaltung_(zahlungs_verwaltung),
      schranke_(ausfahrt_schranke)
{
}

// Jede angefangene Stunde zaehlt (auf die Sekunde genau), mindestens eine Stunde.
int Bezahlautomat::angefangeneStunden(std::chrono::system_clock::time_point einfahrt,
                                      std::chrono::system_clock::time_point ausfahrt)
{
    const long long sekunden =
        std::chrono::duration_cast<std::chrono::seconds>(ausfahrt - einfahrt).count();
    const long long stunden = (sekunden + SEKUNDEN_PRO_STUNDE - 1) / SEKUNDEN_PRO_STUNDE;
    return static_cast<int>(std::max<long long>(stunden, 1));
}

double Bezahlautomat::parkgebuehrBerechnen(std::chrono::system_clock::time_point einfahrt,
                                           std::chrono::system_clock::time_point ausfahrt)
{
    const int stunden = angefangeneStunden(einfahrt, ausfahrt);
    const int volle_tage = stunden / STUNDEN_PRO_TAG;
    const int rest_stunden = stunden % STUNDEN_PRO_TAG;
    return volle_tage * TAGESHOECHSTSATZ
           + std::min(rest_stunden * PREIS_PRO_STUNDE, TAGESHOECHSTSATZ);
}

ZahlungsErgebnis Bezahlautomat::kartenzahlungNFCVerarbeiten(Zahlung& zahlung, KalenderMonat heute)
{
    if (!status_) {
        throw std::runtime_error("Bezahlautomat (" + standort_ + ") ist nicht verfuegbar.");
    }

    qInfo("Bezahlautomat: %.2f EUR per %s.", zahlung.getBetrag(),
          Zahlung::methodeText(zahlung.getZahlungsmethode()).c_str());
    const ZahlungsErgebnis ergebnis = zahlungs_verwaltung_.zahlungspruefungDurchfuehren(zahlung, heute);
    if (ergebnis == ZahlungsErgebnis::Erfolgreich) {
        zahlungs_verwaltung_.zahlungsfreigabeDurchfuehren(zahlung);
    }
    return ergebnis;
}

std::string Bezahlautomat::zahlungsbestaetigungSchicken(ZahlungsErgebnis ergebnis) const
{
    if (ergebnis == ZahlungsErgebnis::Erfolgreich) {
        return "Zahlung erfolgreich. Gute Fahrt!";
    }
    return "Zahlung abgelehnt: " + Zahlung::ergebnisText(ergebnis) + ".";
}

void Bezahlautomat::ausfahrtFreigeben()
{
    schranke_.oeffnen();
}
