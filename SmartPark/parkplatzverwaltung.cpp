#include "ParkplatzVerwaltung.h"
#include <iostream>

ParkplatzVerwaltung::ParkplatzVerwaltung()
{
}
void ParkplatzVerwaltung::stellplatzZuweisen()
{
    std::cout << "Ein Stellplatz wurde zugewiesen.\n";
}

void ParkplatzVerwaltung::stellplatzStatusZeigen()
{
    std::cout << "Der Stellplatzstatus wird angezeigt.\n";
}

void ParkplatzVerwaltung::stellplatzFreigeben()
{
    std::cout << "Ein Stellplatz wurde freigegeben.\n";
}