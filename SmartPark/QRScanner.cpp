#include "QRScanner.h"

#include <iostream>
#include <string>

QRScanner::QRScanner()
    : status_(true),
    parkhaus_verwaltung_(nullptr),
    praesenz_sensor_(nullptr)
{
}

void QRScanner::QRCodeScan()
{
    if (!status_) {
        std::cout << "QR-Scanner ist nicht verfuegbar."
                  << std::endl;
        return;
    }

    std::string gescannterQRCode;

    std::cout << "Bitte QR-Code scannen: ";
    std::getline(std::cin, gescannterQRCode);

    if (gescannterQRCode.empty()) {
        std::cout << "QR-Code konnte nicht gelesen werden."
                  << std::endl;
        LEDLeuchtet(LEDFarbe::Rot);
        return;
    }

    std::cout << "QR-Code erfolgreich gelesen: "
              << gescannterQRCode << std::endl;

    // TODO: Verify the scanned QR code against the existing tickets.
    // TODO: Send the confirmation request to ParkhausVerwaltung.
}

void QRScanner::bestaetigung()
{
    if (!status_) {
        std::cout << "QR-Scanner ist nicht verfuegbar."
                  << std::endl;
        return;
    }

    // TODO: Compare the assigned parking space with the
    // actual occupied parking space.

    std::cout << "Die Stellplatzbestaetigung ist noch nicht "
                 "implementiert."
              << std::endl;
}

void QRScanner::LEDLeuchtet(LEDFarbe farbe)
{
    switch (farbe) {
    case LEDFarbe::Gruen:
        std::cout << "LED: Green" << std::endl;
        break;

    case LEDFarbe::Rot:
        std::cout << "LED: Red" << std::endl;
        break;

    case LEDFarbe::Gelb:
        std::cout << "LED: Yellow" << std::endl;
        break;
    }
}
