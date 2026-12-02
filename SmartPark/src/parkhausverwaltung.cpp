#include "parkhausverwaltung.h"
#include "hub.h"
#include <iostream>

ParkhausVerwaltung::ParkhausVerwaltung()

    : anzahlFreiePlaetze(0),
    berichtVerwaltung(nullptr),
    hUB(new HUB(this)),
    ticketAutomat{},
    ticketVerwaltung(nullptr),
    qRScanner{}
{
}

bool ParkhausVerwaltung::hasFreeSpot() const
{
    return anzahlFreiePlaetze > 0;
}

void ParkhausVerwaltung::warnMeldungen() const
{
    if (!hasFreeSpot())
    {
        std::cout << "Warnung: Keine freien Parkplaetze!\n";
    }
}

void ParkhausVerwaltung::increaseAnzahl()
{
    ++anzahlFreiePlaetze;
    hUB->aktualisieren();
}

void ParkhausVerwaltung::decreaseAnzahl()
{
    if (anzahlFreiePlaetze > 0)
    {
        --anzahlFreiePlaetze;
        hUB->aktualisieren();
    }
}

void ParkhausVerwaltung::updateState() const
{
    std::cout << "Freie Parkplaetze: "
              << anzahlFreiePlaetze << '\n';
}
ParkhausVerwaltung::~ParkhausVerwaltung()
{
    delete hUB;
}