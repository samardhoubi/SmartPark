#include "zahlung.h"

Zahlung::Zahlung(double betrag, const std::string& zahlungsmethode)
    : betrag_(betrag),
    zahlungsmethode_(zahlungsmethode),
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
