
#include "bericht.h"

#include <iostream>
#include <fstream>

Bericht::Bericht()
    : datum(""),
    fehlerTyp(""),
    beschreibung(""),
    berichtVerwaltung(nullptr)
{
}

void Bericht::erstellung()
{
    std::cout << "Datum eingeben: ";
    std::getline(std::cin, datum);

    std::cout << "Fehlertyp eingeben: ";
    std::getline(std::cin, fehlerTyp);

    std::cout << "Beschreibung eingeben: ";
    std::getline(std::cin, beschreibung);
}
void Bericht::datenSetzen(const std::string& datum,
                          const std::string& fehlerTyp,
                          const std::string& beschreibung)
{
    this->datum = datum;
    this->fehlerTyp = fehlerTyp;
    this->beschreibung = beschreibung;
}

void Bericht::speicherung()
{
    std::ofstream datei("berichte.txt", std::ios::app);

    if (!datei.is_open())
    {
        std::cerr << "Fehler: Bericht konnte nicht gespeichert werden.\n";
        return;
    }

    datei << "Datum: " << datum << '\n';
    datei << "Fehlertyp: " << fehlerTyp << '\n';
    datei << "Beschreibung: " << beschreibung << '\n';
    datei << "------------------------\n";

    datei.close();

    std::cout << "Bericht erfolgreich gespeichert.\n";
}
