#include "bezahlautomat.h"
#include "zahlungsverwaltung.h"
#include "schranke.h"

#include <QDebug>

Bezahlautomat::Bezahlautomat(ZahlungsVerwaltung* zahlungs_verwaltung, Schranke* schranke)
    : standort_("Ausfahrt"),
    status_(true),
    zahlungs_verwaltung_(zahlungs_verwaltung),
    schranke_(schranke)
{
    if (zahlungs_verwaltung_ != nullptr) {
        zahlungs_verwaltung_->bezahlautomat_ = this;
    }
}

void Bezahlautomat::kartenzahlungNFCVerarbeiten() {
    if (!status_) {
        qWarning("Bezahlautomat ist nicht verfuegbar.");
        return;
    }

    qInfo("Bitte Karte oder Smartphone an das Terminal halten...");
}

bool Bezahlautomat::zahlungsbestaetigungSchicken(Zahlung* zahlung) {
    if (zahlungs_verwaltung_ == nullptr
        || !zahlungs_verwaltung_->zahlungspruefungDurchfuehren(zahlung)) {
        qWarning("Zahlung abgelehnt. Die Schranke bleibt geschlossen.");
        return false;
    }

    qInfo("Zahlung bestaetigt.");
    zahlungs_verwaltung_->zahlungsfreigabeDurchfuehren();
    return true;
}

void Bezahlautomat::ausfahrtFreigeben() {
    if (schranke_ != nullptr) {
        schranke_->oeffnen();
        qInfo("Ausfahrt freigegeben: Schranke geoeffnet.");
    }
}
