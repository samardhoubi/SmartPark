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

    BerichtVerwaltung* berichtVerwaltung;

public:
    Bericht();
    void datenSetzen(const std::string& datum,
                     const std::string& fehlerTyp,
                     const std::string& beschreibung);
    void erstellung();
    void speicherung();
};

#endif