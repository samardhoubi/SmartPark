#include "zahlungsverwaltung.h"
#include "zahlung.h"
#include "bezahlautomat.h"

ZahlungsVerwaltung::ZahlungsVerwaltung()
    : zahlungen_{},
    bezahlautomat_(nullptr),
    parkhaus_verwaltung_(nullptr)
{
}

bool ZahlungsVerwaltung::zahlungspruefungDurchfuehren(Zahlung* zahlung) {
    if (zahlung == nullptr || !zahlung->zahlungspruefung()) {
        return false;
    }
    zahlung->zahlungsbestaetigung();
    zahlungen_.push_back(zahlung);
    return true;
}

void ZahlungsVerwaltung::zahlungsfreigabeDurchfuehren() {
    if (bezahlautomat_ != nullptr) {
        bezahlautomat_->ausfahrtFreigeben();
    }
}
