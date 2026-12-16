#include "TicketVerwaltung.h"
#include "RoutenPlanung.h"

#include <QDebug>

#include <algorithm>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>

namespace {
const int QR_NUMMER_STELLEN = 6;
}

TicketVerwaltung::TicketVerwaltung()
    : ziel_punkt_(""),
      tickets_{},
      naechste_ticket_nummer_(1)
{
}

void TicketVerwaltung::setZielPunkt(const std::string& ziel_punkt)
{
    ziel_punkt_ = ziel_punkt;
}

const Ticket& TicketVerwaltung::TicketErstellen(const std::string& kennzeichen,
                                                std::chrono::system_clock::time_point einfahrt_zeit)
{
    if (ziel_punkt_.empty()) {
        throw std::runtime_error("Kein Stellplatz zugewiesen - kein Ticket.");
    }
    if (hatGueltigesTicket(kennzeichen)) {
        throw std::runtime_error("Fahrzeug " + kennzeichen + " hat bereits ein gueltiges Ticket.");
    }

    auto ticket = std::make_unique<Ticket>(ziel_punkt_, kennzeichen, einfahrt_zeit);

    RoutenPlanung routen_planung(*ticket);
    if (!routen_planung.routeBerechnen()) {
        throw std::runtime_error("Keine Route zu Stellplatz " + ziel_punkt_ + ".");
    }
    ticket->route_ = routen_planung.routeAnzeigen();
    ticket->qrcode_ = qrCodeErzeugen();

    ziel_punkt_.clear();

    tickets_.push_back(std::move(ticket));
    qInfo("Ticket %s fuer %s erstellt.", tickets_.back()->qrcode_.c_str(), kennzeichen.c_str());
    return *tickets_.back();
}

bool TicketVerwaltung::TicketSpeichern(const std::string& datei_pfad) const
{
    std::ofstream datei(datei_pfad);
    if (!datei.is_open()) {
        qWarning("Fehler beim Speichern der Tickets in '%s'.", datei_pfad.c_str());
        return false;
    }

    for (const auto& ticket : tickets_) {
        datei << ticket->qrcode_ << ';'
              << ticket->kennzeichen_ << ';'
              << ticket->getStatusText() << ';'
              << ticket->zugewiesener_stell_platz_ << ';'
              << ticket->route_ << '\n';
    }
    qInfo("%zu Ticket(s) gespeichert.", tickets_.size());
    return true;
}

bool TicketVerwaltung::TicketStatusPrufen(const std::string& qr_code) const
{
    const auto gefunden = ticketSuchen(qr_code);
    if (gefunden == tickets_.end()) {
        qWarning("Ticket %s ist unbekannt.", qr_code.c_str());
        return false;
    }

    const Ticket& ticket = **gefunden;
    qInfo("Ticket %s ist %s.", qr_code.c_str(), ticket.getStatusText().c_str());
    return ticket.status_ == TicketStatus::Gueltig;
}

bool TicketVerwaltung::ticketEntwerten(const std::string& qr_code)
{
    const auto gefunden = ticketSuchen(qr_code);
    if (gefunden == tickets_.end() || (*gefunden)->status_ != TicketStatus::Gueltig) {
        return false;
    }

    (*gefunden)->status_ = TicketStatus::Verwendet;
    return true;
}

bool TicketVerwaltung::hatGueltigesTicket(const std::string& kennzeichen) const
{
    return gueltigesTicketSuchen(kennzeichen) != tickets_.end();
}

const Ticket& TicketVerwaltung::ticketZuQrCode(const std::string& qr_code) const
{
    const auto gefunden = ticketSuchen(qr_code);
    if (gefunden == tickets_.end()) {
        throw std::out_of_range("Ticket " + qr_code + " ist unbekannt.");
    }
    return **gefunden;
}

const Ticket& TicketVerwaltung::gueltigesTicketZuKennzeichen(const std::string& kennzeichen) const
{
    const auto gefunden = gueltigesTicketSuchen(kennzeichen);
    if (gefunden == tickets_.end()) {
        throw std::out_of_range("Kein gueltiges Ticket fuer " + kennzeichen + ".");
    }
    return **gefunden;
}

std::vector<std::reference_wrapper<const Ticket>> TicketVerwaltung::getGueltigeTickets() const
{
    std::vector<std::reference_wrapper<const Ticket>> gueltige;
    for (const auto& ticket : tickets_) {
        if (ticket->status_ == TicketStatus::Gueltig) {
            gueltige.push_back(std::cref(*ticket));
        }
    }
    return gueltige;
}

TicketVerwaltung::TicketListe::const_iterator
TicketVerwaltung::ticketSuchen(const std::string& qr_code) const
{
    return std::find_if(tickets_.begin(), tickets_.end(),
                        [&qr_code](const std::unique_ptr<Ticket>& ticket) {
                            return ticket->qrcode_ == qr_code;
                        });
}

TicketVerwaltung::TicketListe::const_iterator
TicketVerwaltung::gueltigesTicketSuchen(const std::string& kennzeichen) const
{
    return std::find_if(tickets_.begin(), tickets_.end(),
                        [&kennzeichen](const std::unique_ptr<Ticket>& ticket) {
                            return ticket->kennzeichen_ == kennzeichen
                                   && ticket->status_ == TicketStatus::Gueltig;
                        });
}

std::string TicketVerwaltung::qrCodeErzeugen()
{
    std::ostringstream qr_code;
    qr_code << "SP-" << std::setw(QR_NUMMER_STELLEN) << std::setfill('0')
            << naechste_ticket_nummer_++;
    return qr_code.str();
}
