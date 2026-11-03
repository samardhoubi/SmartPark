
#include <iostream>

#include "Ticketverwaltung/Ticket.h"
#include "Ticketverwaltung/TicketVerwaltung.h"
#include "Ticketverwaltung/TicketAutomat.h"
#include "Ticketverwaltung/QRScanner.h"
#include "Ticketverwaltung/RoutenPlanung.h"

int main() {
    std::cout << "SmartPark system started." << std::endl;

    TicketVerwaltung ticket_verwaltung;
    TicketAutomat ticket_automat;
    QRScanner qr_scanner;
    Ticket ticket;
    RoutenPlanung routen_planung;

    std::cout << "Ticketverwaltung module initialized."
              << std::endl;

    return 0;
}
