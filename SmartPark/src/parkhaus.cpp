#include "parkhaus.h"

#include <iostream>

Parkhaus::Parkhaus()
    : name(""),
    ebenenAnzahl(0),
    adresse(""),
    bezahltAutomat(nullptr),
    Schranke(nullptr)
{
}

void Parkhaus::zustandsuebersicht() const
{
    std::cout << "Parkhaus: " << name << std::endl;
    std::cout << "Anzahl der Ebenen: " << ebenenAnzahl << std::endl;
    std::cout << "Adresse: " << adresse << std::endl;

    std::cout << "Anzahl der Sensoren: " << sensor.size() << std::endl;
}