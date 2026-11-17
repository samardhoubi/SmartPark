
cmake_minimum_required(VERSION 3.16)

project(SmartPark LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


add_executable(SmartPark
    main.cpp
    Ticket.h
    Ticket.cpp

    TicketVerwaltung.h
    TicketVerwaltung.cpp

    TicketAutomat.h
    TicketAutomat.cpp

    QRScanner.h
    QRScanner.cpp

    RoutenPlanung.h
    RoutenPlanung.cpp

    sensor.h
    sensor.cpp

    naeherungssensor.h
    naeherungssensor.cpp

    praesenzsensor.h
    praesenzsensor.cpp

    schranke.h
    schranke.cpp

    parkhaus.h
    parkhaus.cpp

    parkhausverwaltung.h
    parkhausverwaltung.cpp

    parkplatzverwaltung.h
    parkplatzverwaltung.cpp

    hub.h
    hub.cpp

    bericht.h
    bericht.cpp

    berichtverwaltung.h
    berichtverwaltung.cpp

    zahlung.h
    zahlung.cpp

    zahlungsverwaltung.h
    zahlungsverwaltung.cpp

    bezahlautomat.h
    bezahlautomat.cpp

)
add_executable(SmartParkTests
    test_mainPark.cpp

    hub.cpp
    parkhausverwaltung.cpp
    parkplatzverwaltung.cpp
    bericht.cpp
    berichtverwaltung.cpp
)
