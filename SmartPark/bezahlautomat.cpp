#include "bezahlautomat.h"
#include "zahlungsverwaltung.h"
#include "schranke.h"

#include <iostream>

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
        std::cout << "Bezahlautomat ist nicht verfuegbar."
                  << std::endl;
        return;
    }

    std::cout << "Bitte Karte oder Smartphone an das Terminal halten..."
              << std::endl;
}

bool Bezahlautomat::zahlungsbestaetigungSchicken(Zahlung* zahlung) {
    if (zahlungs_verwaltung_ == nullptr
        || !zahlungs_verwaltung_->zahlungspruefungDurchfuehren(zahlung)) {
        std::cout << "Zahlung abgelehnt. Die Schranke bleibt geschlossen."
                  << std::endl;
        return false;
    }

    std::cout << "Zahlung bestaetigt." << std::endl;
    zahlungs_verwaltung_->zahlungsfreigabeDurchfuehren();
    return true;
}

void Bezahlautomat::ausfahrtFreigeben() {
    if (schranke_ != nullptr) {
        schranke_->oeffnen();
        std::cout << "Ausfahrt freigegeben: Schranke geoeffnet."
                  << std::endl;
    }
}
