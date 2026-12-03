#ifndef PARKPLATZVERWALTUNG_H
#define PARKPLATZVERWALTUNG_H

#include <vector>

class ParkplatzVerwaltung
{
private:
    std::vector<bool> stellplaetze;

public:
    ParkplatzVerwaltung();

    int stellplatzZuweisen();
    void stellplatzStatusZeigen();
    void stellplatzFreigeben();
    void stellplatzFreigeben(int stellplatz);
};

#endif
