#include "berichtverwaltung.h"
#include "bericht.h"

#include <iostream>
#include <fstream>
#include <string>


BerichtVerwaltung::BerichtVerwaltung()
{
}
void BerichtVerwaltung::BerichtErstellen()
{
    Bericht* bericht = new Bericht();

    bericht->erstellung();

    berichte.push_back(bericht);
}

void BerichtVerwaltung::BerichtSpeichern()
{
    for (Bericht* bericht : berichte)
    {
        if (bericht != nullptr)
        {
            bericht->speicherung();
        }
    }
}

void BerichtVerwaltung::BerichtAbrufen()
{
    std::ifstream datei("berichte.txt");

    if (datei.is_open())
    {
        std::string zeile;

        while (std::getline(datei, zeile))
        {
            std::cout << zeile << std::endl;
        }

        datei.close();
    }
    else
    {
        std::cout << "Keine gespeicherten Berichte gefunden."
                  << std::endl;
    }
}

