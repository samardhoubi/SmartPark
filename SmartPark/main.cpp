
#include <iostream>

#include "Ticket.h"
#include "TicketVerwaltung.h"
#include "TicketAutomat.h"
#include "QRScanner.h"
#include "RoutenPlanung.h"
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
