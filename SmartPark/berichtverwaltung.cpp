#include "berichtverwaltung.h"
#include "bericht.h"

void BerichtVerwaltung::BerichtErstellen()
{
}

void BerichtVerwaltung::BerichtSpeichern()
{
}

void BerichtVerwaltung::BerichtAbrufen()
{
    for (Bericht* bericht : berichte)
    {
        if (bericht != nullptr)
        {
            bericht->erstellung();
        }
    }
}

