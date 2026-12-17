#ifndef ROUTENPLANUNG_H
#define ROUTENPLANUNG_H

#include <string>
#include <vector>

class Ticket;

class RoutenPlanung {
public:
    struct Feld {
        int ebene;
        int zeile;
        int spalte;

        bool operator==(const Feld& anderes) const
        {
            return ebene == anderes.ebene && zeile == anderes.zeile && spalte == anderes.spalte;
        }
    };

private:
    std::string route_;
    std::vector<Feld> pfad_;
    const Ticket& ticket_;

public:
    explicit RoutenPlanung(const Ticket& ticket);

    bool routeBerechnen();
    bool routeZurAusfahrtBerechnen(int stellplatz);
    std::string routeAnzeigen() const;

    const std::vector<Feld>& getPfad() const { return pfad_; }
    static int getAnzahlEbenen();
    static const std::vector<std::string>& getGrundriss(int ebene);
    static int getAnzahlStellplaetze();

    static int ebeneVonStellplatz(const std::string& stellplatz);
};

#endif // ROUTENPLANUNG_H
