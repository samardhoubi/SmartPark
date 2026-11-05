#include "zahlung.h"

Zahlung::Zahlung()
    : betrag_(0.0),
    zahlungsmethode_(""),
    status_("offen"),
    zahlungs_verwaltung_(nullptr)
{
}

bool Zahlung::zahlungspruefung() {
    return betrag_ > 0.0 && !zahlungsmethode_.empty();
}

void Zahlung::zahlungsbestaetigung() {
    status_ = "bestaetigt";
}
