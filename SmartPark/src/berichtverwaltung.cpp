#include "berichtverwaltung.h"
#include "bericht.h"
#include <iostream>
#include <fstream>
#include <string>

BerichtVerwaltung::BerichtVerwaltung()
{
}

// Destructor: deletes all dynamically created reports
BerichtVerwaltung::~BerichtVerwaltung()
{
    for (Bericht* bericht : berichte)
    {
        delete bericht;
    }

    berichte.clear();
}

// Create a new report
void BerichtVerwaltung::BerichtErstellen()
{
    Bericht* bericht = new Bericht();

    bericht->erstellung();

    berichte.push_back(bericht);
}
void BerichtVerwaltung::BerichtErstellen(
    const std::string& datum,
    const std::string& fehlerTyp,
    const std::string& beschreibung)
{
    Bericht* bericht = new Bericht();

    bericht->datenSetzen(datum, fehlerTyp, beschreibung);

    berichte.push_back(bericht);
}
// Save all reports
void BerichtVerwaltung::BerichtSpeichern()
{
    for (Bericht* bericht : berichte)
    {
        if (bericht != nullptr)
        {
            bericht->speicherung();
            delete bericht;
        }
    }

    berichte.clear();
}
// Retrieve and display saved reports
void BerichtVerwaltung::BerichtAbrufen()
{
    std::ifstream datei("berichte.txt");

    if (datei.is_open())
    {
        std::string zeile;

        while (std::getline(datei, zeile))
        {
            std::cout << zeile << '\n';
        }

        datei.close();
    }
    else
    {
        std::cout << "Keine gespeicherten Berichte gefunden.\n";
    }
}
