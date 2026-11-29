#ifndef ROUTENPLANUNG_H
#define ROUTENPLANUNG_H

#include <string>
#include <vector>

class Ticket;


class RoutenPlanung {
public:
    // used to draw the route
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
    std::vector<Feld> pfad_;  // route as grid cells (for the GUI)
    const Ticket& ticket_;

public:
    explicit RoutenPlanung(const Ticket& ticket);

    bool routeBerechnen();
    std::string routeAnzeigen() const;

    // route cells and floor plans, so the GUI can draw the same layout as A*
    const std::vector<Feld>& getPfad() const { return pfad_; }
    static int getAnzahlEbenen();
    static const std::vector<std::string>& getGrundriss(int ebene);
    static int getAnzahlStellplaetze();

    // level of a parking spot ;
    static int ebeneVonStellplatz(const std::string& stellplatz);
};

#endif // ROUTENPLANUNG_H
