#ifndef ROUTENPLANUNG_H
#define ROUTENPLANUNG_H

#include <string>

class Ticket;

class RoutenPlanung {
private:
    std::string route_;
    Ticket* ticket_;

public:
    RoutenPlanung(Ticket* ticket);

    void routeBerechnen();
    void routeAnzeigen();
};

#endif // ROUTENPLANUNG_H