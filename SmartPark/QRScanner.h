#ifndef QRSCANNER_H
#define QRSCANNER_H

class ParkhausVerwaltung;
class PraesenzSensor;

enum class LEDFarbe {
    Gruen,
    Rot,
    Gelb
};

class QRScanner {
private:
    bool status_;
    ParkhausVerwaltung* parkhaus_verwaltung_;
    PraesenzSensor* praesenz_sensor_;

public:
    QRScanner();

    void QRCodeScan();
    void bestaetigung();
    void LEDLeuchtet(LEDFarbe farbe);
};

#endif // QRSCANNER_H