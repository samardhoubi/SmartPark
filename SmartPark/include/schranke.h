#ifndef SCHRANKE_H
#define SCHRANKE_H

#include <string>

enum class SchrankenTyp {
    Einfahrt,
    Ausfahrt
};

class Schranke {
private:
    SchrankenTyp typ_;
    bool offen_;

public:
    explicit Schranke(SchrankenTyp typ);

    SchrankenTyp getTyp() const { return typ_; }
    std::string getTypText() const;
    bool istOffen() const { return offen_; }

    void oeffnen();
    void schliessen();
};

#endif // SCHRANKE_H
