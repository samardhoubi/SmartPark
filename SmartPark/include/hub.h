#ifndef HUB_H
#define HUB_H

class ParkhausVerwaltung;

class HUB
{
private:
    bool aktiv;
    ParkhausVerwaltung* parkhausVerwaltung;

public:
    HUB(ParkhausVerwaltung* verwaltung = nullptr);
    void aktualisieren();
};

#endif