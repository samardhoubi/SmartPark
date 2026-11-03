#include "QRScanner.h"
#include <iostream>

QRScanner::QRScanner()
    : status_(true),
    parkhaus_verwaltung_(nullptr),
    praesenz_sensor_(nullptr)
{
}

void QRScanner::QRCodeScan() {
    if (status_) {
        std::cout << "Scanning QR code..." << std::endl;
    } else {
        std::cout << "QR scanner is unavailable." << std::endl;
    }
}

void QRScanner::bestaetigung() {
    if (status_) {
        std::cout << "QR code confirmed." << std::endl;
    } else {
        std::cout << "QR code could not be confirmed." << std::endl;
    }
}

void QRScanner::LEDLeuchtet(LEDFarbe farbe) {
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

void QRScanner::setParkhausVerwaltung(
    ParkhausVerwaltung* parkhaus_verwaltung) {
    parkhaus_verwaltung_ = parkhaus_verwaltung;
}

void QRScanner::setPraesenzSensor(
    PraesenzSensor* praesenz_sensor) {
    praesenz_sensor_ = praesenz_sensor;
}