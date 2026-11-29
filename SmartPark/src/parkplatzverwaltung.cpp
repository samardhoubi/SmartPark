#include "ParkplatzVerwaltung.h"
#include <iostream>

ParkplatzVerwaltung::ParkplatzVerwaltung()
    : stellplaetze(100, false)
{
}

// Assign a free parking space
int ParkplatzVerwaltung::stellplatzZuweisen()
{
    for (int i = 0; i < stellplaetze.size(); i++)
    {
        if (stellplaetze[i] == false)
        {
            stellplaetze[i] = true;

            std::cout << "Stellplatz "
                      << i + 1
                      << " wurde zugewiesen.\n";

            return i + 1;
        }
    }

    std::cout << "Keine freien Stellplaetze!\n";
    return -1;
}

// Display parking space status
void ParkplatzVerwaltung::stellplatzStatusZeigen()
{
    for (int i = 0; i < stellplaetze.size(); i++)
    {
        std::cout << "Stellplatz " << i + 1 << ": ";

        if (stellplaetze[i])
            std::cout << "Belegt\n";
        else
            std::cout << "Frei\n";
    }
}

// Free a specific parking space
void ParkplatzVerwaltung::stellplatzFreigeben()
{
    for (int i = 0; i < stellplaetze.size(); i++)
    {
        if (stellplaetze[i] == true)
        {
            stellplaetze[i] = false;

            std::cout << "Stellplatz "
                      << i + 1
                      << " wurde freigegeben.\n";

            return;
        }
    }

    std::cout << "Es gibt keinen belegten Stellplatz.\n";
}