#include "RoutenPlanung.h"
#include <iostream>

RoutenPlanung::RoutenPlanung(Ticket* ticket)
    : route_(""),
    ticket_(ticket)
{
}

void RoutenPlanung::routeBerechnen()
{
    // TODO: Implement A* algorithm.
}

void RoutenPlanung::routeAnzeigen()
{
    if (!route_.empty()) {
        std::cout << "Berechnete Route: "
                  << route_ << std::endl;
    }
    else {
        std::cout << "Es wurde noch keine Route berechnet."
                  << std::endl;
    }
}