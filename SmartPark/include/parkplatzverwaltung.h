#ifndef PARKPLATZVERWALTUNG_H
#define PARKPLATZVERWALTUNG_H

#include <string>
#include <vector>

enum class StellplatzStatus {
    Frei,
    Reserviert,
    Belegt
};

enum class ParkErgebnis {
    Korrekt,
    FalscherStellplatz,
    OhneReservierung
};

// Verwaltet Reservierung und Belegung der Stellplaetze (Nummern 1..Anzahl).
class ParkplatzVerwaltung {
private:
    struct Stellplatz {
        StellplatzStatus status;
        std::string reserviert_fuer;
        std::string geparktes_kennzeichen;
    };

    std::vector<Stellplatz> stellplaetze_;

    Stellplatz& stellplatz(int nummer);
    const Stellplatz& stellplatz(int nummer) const;

public:
    explicit ParkplatzVerwaltung(int anzahl);

    int getAnzahl() const { return static_cast<int>(stellplaetze_.size()); }
    int getAnzahlFreie() const;
    StellplatzStatus getStatus(int nummer) const;
    const std::string& getReserviertFuer(int nummer) const;
    const std::string& getGeparktesKennzeichen(int nummer) const;

    int stellplatzZuweisen(const std::string& kennzeichen);
    int stellplatzZuweisen(const std::string& kennzeichen, int wunsch_stellplatz);
    bool hatReservierung(const std::string& kennzeichen) const;
    int reservierterStellplatz(const std::string& kennzeichen) const;

    ParkErgebnis stellplatzBelegen(int nummer, const std::string& kennzeichen);
    void stellplatzVerlassen(int nummer);
    void stellplatzFreigeben(int nummer);
    std::string stellplatzStatusZeigen(int nummer) const;
};

#endif // PARKPLATZVERWALTUNG_H
