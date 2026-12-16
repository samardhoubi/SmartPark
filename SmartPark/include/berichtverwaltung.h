#ifndef BERICHTVERWALTUNG_H
#define BERICHTVERWALTUNG_H

#include "bericht.h"

#include <string>
#include <vector>

// Sammelt Berichte, speichert sie in einer Datei und liest sie wieder ein.
class BerichtVerwaltung {
private:
    std::vector<Bericht> berichte_;
    std::size_t gespeicherte_berichte_;

public:
    BerichtVerwaltung();

    void BerichtErstellen(const std::string& datum, const std::string& fehler_typ,
                          const std::string& beschreibung);
    bool BerichtSpeichern(const std::string& datei_pfad = "berichte.txt");
    std::string BerichtAbrufen(const std::string& datei_pfad = "berichte.txt") const;

    const std::vector<Bericht>& getBerichte() const { return berichte_; }
    std::size_t getAnzahlUngespeichert() const { return berichte_.size() - gespeicherte_berichte_; }
};

#endif // BERICHTVERWALTUNG_H
