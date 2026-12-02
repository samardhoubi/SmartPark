#include "hub.h"
#include "parkhausverwaltung.h"
#include <iostream>
#include <QDebug>

HUB::HUB(ParkhausVerwaltung* verwaltung)
    : aktiv(false),
    parkhausVerwaltung(verwaltung)
{}

void HUB::aktualisieren()
{
    if (parkhausVerwaltung == nullptr)
    {
        std::cout << "Keine Parkhausverwaltung verbunden!\n";
        return;
    }

    aktiv = true;

    qInfo() << "HUB: Systemzustand wird aktualisiert.";

    parkhausVerwaltung->updateState();
}