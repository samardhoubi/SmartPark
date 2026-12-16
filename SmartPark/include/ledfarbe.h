#ifndef LEDFARBE_H
#define LEDFARBE_H

#include <string>

// Farben der LEDs am PraesenzSensor und am QR-Scanner.
enum class LEDFarbe {
    Aus,
    Gruen,
    Rot,
    Gelb
};

inline std::string ledFarbeText(LEDFarbe farbe)
{
    switch (farbe) {
    case LEDFarbe::Aus:
        return "aus";
    case LEDFarbe::Gruen:
        return "gruen";
    case LEDFarbe::Rot:
        return "rot";
    case LEDFarbe::Gelb:
        return "gelb";
    }
    return "unbekannt";
}

#endif // LEDFARBE_H
