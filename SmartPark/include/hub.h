#ifndef HUB_H
#define HUB_H

#include <string>

class ParkhausVerwaltung;

// Zentrale Anzeige (HUB): zeigt an der Einfahrt die Zahl der freien Stellplaetze an.
class HUB {
private:
    bool aktiv_;
    const ParkhausVerwaltung& parkhaus_verwaltung_;
    std::string anzeige_text_;

public:
    explicit HUB(const ParkhausVerwaltung& parkhaus_verwaltung);

    bool istAktiv() const { return aktiv_; }
    const std::string& getAnzeigeText() const { return anzeige_text_; }

    void aktualisieren();
};

#endif // HUB_H
