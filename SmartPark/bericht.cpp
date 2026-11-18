#include "bericht.h"
#include <iostream>
#include <fstream>
Bericht::Bericht()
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
void Bericht::speicherung()
{
    std::ofstream datei("berichte.txt", std::ios::app);

    if (datei.is_open())
    {
        datei << "Datum: " << datum << '\n';
        datei << "Fehlertyp: " << fehlerTyp << '\n';
        datei << "Beschreibung: " << beschreibung << '\n';
        datei << "------------------------\n";

        datei.close();
    }
}