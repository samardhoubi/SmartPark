#ifndef PARKHAUS_H
#define PARKHAUS_H
#include <vector>
#include <string>
class Bezahlautomat;
class Schranke;
class Sensor;
class Parkhaus
{
private:
    std::string name;
    int ebenenAnzahl;
    std::string adresse;
    Bezahlautomat* bezahltAutomat;
    Schranke* Schranke;
    std::vector<Sensor*>sensor;
public:
    Parkhaus();
    void zustandsuebersicht() const;
};

#endif