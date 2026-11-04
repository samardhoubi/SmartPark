#ifndef PARKHAUS_H
#define PARKHAUS_H
#include <vector>
#include <string>
class BezahltAutomat;
class Schranke;
class Sensor;
class Parkhaus
{
private:
    std::string name;
    int ebenenAnzahl;
    std::string adresse;
    BezahltAutomat* bezahltAutomat;
    Schranke* Schranke;
    std::vector<Sensor*>sendor;
public:
    Parkhaus();
    void zustandsuebersicht() const;
};

#endif