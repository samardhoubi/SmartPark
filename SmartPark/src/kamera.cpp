#include "kamera.h"

#include <QDebug>

#include <algorithm>
#include <cctype>
#include <stdexcept>

Kamera::Kamera(const std::string& standort)
    : standort_(standort),
    erfasstes_kennzeichen_(""),
    status_(true)
{
}

void Kamera::fahrzeugErfassen(const std::string& kennzeichen)
{
    erfasstes_kennzeichen_ = kennzeichen;
}

void Kamera::fahrzeugEntfernt()
{
    erfasstes_kennzeichen_.clear();
}

std::string Kamera::kennzeichenErkennen() const
{
    if (!status_) {
        throw std::runtime_error("Kamera " + standort_ + " ist ausser Betrieb.");
    }
    if (!hatFahrzeug()) {
        throw std::runtime_error("Kamera " + standort_ + ": kein Fahrzeug im Bild.");
    }
    if (!kennzeichenLesbar(erfasstes_kennzeichen_)) {
        throw std::runtime_error("Kamera " + standort_ + ": Kennzeichen nicht lesbar.");
    }

    qInfo("Kamera %s: Kennzeichen %s erkannt.", standort_.c_str(), erfasstes_kennzeichen_.c_str());
    return erfasstes_kennzeichen_;
}

// Lesbar ist jedes Kennzeichen mit mindestens einem Buchstaben oder einer Ziffer.
bool Kamera::kennzeichenLesbar(const std::string& kennzeichen)
{
    return std::any_of(kennzeichen.begin(), kennzeichen.end(),
                       [](unsigned char zeichen) { return std::isalnum(zeichen) != 0; });
}
