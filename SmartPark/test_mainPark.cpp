#include "hub.h"
#include "parkhausverwaltung.h"
#include "parkplatzverwaltung.h"
#include "berichtverwaltung.h"

#include <iostream>

int main()
{
    std::cout << "========== SMARTPARK TESTS =========="
              << std::endl;

    // Test 1: HUB
    std::cout << "\n--- Test HUB ---" << std::endl;

    HUB hub;
    hub.aktualisieren();

    std::cout << "HUB wurde aktualisiert!"
              << std::endl;


    // Test 2: ParkhausVerwaltung
    std::cout << "\n--- Test ParkhausVerwaltung ---"
              << std::endl;

    ParkhausVerwaltung parkhaus;

    std::cout << "Anfangszustand:" << std::endl;
    parkhaus.updateState();

    parkhaus.increaseAnzahl();

    std::cout << "Nach increaseAnzahl():" << std::endl;
    parkhaus.updateState();

    parkhaus.decreaseAnzahl();

    std::cout << "Nach decreaseAnzahl():" << std::endl;
    parkhaus.updateState();

    parkhaus.warnMeldungen();


    // Test 3: ParkplatzVerwaltung
    std::cout << "\n--- Test ParkplatzVerwaltung ---"
              << std::endl;

    ParkplatzVerwaltung parkplatz;

    parkplatz.stellplatzZuweisen();
    parkplatz.stellplatzStatusZeigen();
    parkplatz.stellplatzFreigeben();


    // Test 4: BerichtVerwaltung
    std::cout << "\n--- Test BerichtVerwaltung ---"
              << std::endl;

    BerichtVerwaltung bericht;

    bericht.BerichtErstellen();
    bericht.BerichtSpeichern();
    bericht.BerichtAbrufen();


    std::cout << "\n========== TESTS ENDE =========="
              << std::endl;

    return 0;
}
