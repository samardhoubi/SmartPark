#include "bezahlautomat.h"
#include "zahlungsverwaltung.h"
#include "schranke.h"

Bezahlautomat::Bezahlautomat()
    : standort_(""),
    status_(true),
    zahlungs_verwaltung_(nullptr),
    schranke_(nullptr)
{
}

void Bezahlautomat::kartenzahlungNFCVerarbeiten() {
}

void Bezahlautomat::zahlungsbestaetigungSchicken(Zahlung* zahlung) {
    if (zahlungs_verwaltung_ != nullptr
        && zahlungs_verwaltung_->zahlungspruefungDurchfuehren(zahlung)) {
        zahlungs_verwaltung_->zahlungsfreigabeDurchfuehren();
    }
}

void Bezahlautomat::ausfahrtFreigeben() {
    if (schranke_ != nullptr) {
        schranke_->oeffnen();
    }
}
