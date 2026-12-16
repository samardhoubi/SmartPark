#ifndef BERICHT_H
#define BERICHT_H

#include <string>

// Ein Fehler- oder Ereignisbericht (z.B. Falschparker, abgelehnte Zahlung).
class Bericht {
private:
    std::string datum_;
    std::string fehler_typ_;
    std::string beschreibung_;

public:
    Bericht(const std::string& datum, const std::string& fehler_typ, const std::string& beschreibung);

    const std::string& getDatum() const { return datum_; }
    const std::string& getFehlerTyp() const { return fehler_typ_; }
    const std::string& getBeschreibung() const { return beschreibung_; }

    std::string erstellung() const;
    bool speicherung(const std::string& datei_pfad) const;
};

#endif // BERICHT_H
