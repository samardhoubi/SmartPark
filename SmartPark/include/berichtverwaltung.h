
#ifndef BERICHTVERWALTUNG_H
#define BERICHTVERWALTUNG_H
#include <string>
#include <vector>

class Bericht;

class BerichtVerwaltung
{
private:
    std::vector<Bericht*> berichte;

public:
    BerichtVerwaltung();
    ~BerichtVerwaltung();


    // Copying is disabled to avoid double deletion
    BerichtVerwaltung(const BerichtVerwaltung&) = delete;
    BerichtVerwaltung& operator=(const BerichtVerwaltung&) = delete;
    void BerichtErstellen();
    void BerichtErstellen(const std::string& datum,
                          const std::string& fehlerTyp,
                          const std::string& beschreibung);
    void BerichtSpeichern();
    void BerichtAbrufen();
};

#endif
