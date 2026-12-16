#include "berichtverwaltung.h"

#include <QDebug>

#include <fstream>
#include <sstream>

BerichtVerwaltung::BerichtVerwaltung()
    : berichte_{},
      gespeicherte_berichte_(0)
{
}

void BerichtVerwaltung::BerichtErstellen(const std::string& datum, const std::string& fehler_typ,
                                         const std::string& beschreibung)
{
    berichte_.emplace_back(datum, fehler_typ, beschreibung);
    qInfo("Bericht erstellt: %s - %s", fehler_typ.c_str(), beschreibung.c_str());
}

bool BerichtVerwaltung::BerichtSpeichern(const std::string& datei_pfad)
{
    while (gespeicherte_berichte_ < berichte_.size()) {
        if (!berichte_[gespeicherte_berichte_].speicherung(datei_pfad)) {
            return false;
        }
        ++gespeicherte_berichte_;
    }
    qInfo("Alle Berichte in '%s' gespeichert.", datei_pfad.c_str());
    return true;
}

std::string BerichtVerwaltung::BerichtAbrufen(const std::string& datei_pfad) const
{
    std::ifstream datei(datei_pfad);
    if (!datei.is_open()) {
        qInfo("Keine gespeicherten Berichte gefunden.");
        return "";
    }
    std::ostringstream inhalt;
    inhalt << datei.rdbuf();
    return inhalt.str();
}
