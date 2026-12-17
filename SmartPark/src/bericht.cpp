#include "bericht.h"

#include <QDebug>

#include <fstream>

Bericht::Bericht(const std::string& datum, const std::string& fehler_typ, const std::string& beschreibung)
    : datum_(datum),
    fehler_typ_(fehler_typ),
    beschreibung_(beschreibung)
{
}

std::string Bericht::erstellung() const
{
    return "Datum: " + datum_ + "\n"
                                "Fehlertyp: " + fehler_typ_ + "\n"
                           "Beschreibung: " + beschreibung_ + "\n"
                             "------------------------\n";
}

bool Bericht::speicherung(const std::string& datei_pfad) const
{
    std::ofstream datei(datei_pfad, std::ios::app);
    if (!datei.is_open()) {
        qWarning("Bericht konnte nicht in '%s' gespeichert werden.", datei_pfad.c_str());
        return false;
    }
    datei << erstellung();
    return true;
}
