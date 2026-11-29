#ifndef BERICHTVERWALTUNG_H
#define BERICHTVERWALTUNG_H

#include <vector>

class Bericht;

class BerichtVerwaltung
{
private:
    std::vector<Bericht*> berichte;

public:
    BerichtVerwaltung();
    void BerichtErstellen();
    void BerichtSpeichern();
    void BerichtAbrufen();

};

#endif