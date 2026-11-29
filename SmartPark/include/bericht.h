#ifndef BERICHT_H
#define BERICHT_H

#include <string>
class BerichtVerwaltung;
class Bericht
{
private:
    std::string datum;
    std::string fehlerTyp;
    std::string beschreibung;
    BerichtVerwaltung* BerichtVerwaltung;
public:
    Bericht();
    void erstellung();
    void speicherung();
};

#endif