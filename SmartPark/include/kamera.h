#ifndef KAMERA_H
#define KAMERA_H

#include <string>

// Kennzeichenerkennung (ANPR-Kamera) an Einfahrt, Ausfahrt und an jedem Stellplatz.
class Kamera {
private:
    std::string standort_;
    std::string erfasstes_kennzeichen_;
    bool status_;

public:
    explicit Kamera(const std::string& standort);

    const std::string& getStandort() const { return standort_; }
    bool getStatus() const { return status_; }
    void setStatus(bool status) { status_ = status; }

    void fahrzeugErfassen(const std::string& kennzeichen);
    void fahrzeugEntfernt();
    bool hatFahrzeug() const { return !erfasstes_kennzeichen_.empty(); }

    std::string kennzeichenErkennen() const;

    static bool kennzeichenLesbar(const std::string& kennzeichen);
};

#endif // KAMERA_H
