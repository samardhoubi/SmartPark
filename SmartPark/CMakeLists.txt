cmake_minimum_required(VERSION 3.16)

project(SmartPark LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(SmartPark


    Ticketverwaltung/Ticket.h
    Ticketverwaltung/Ticket.cpp

    Ticketverwaltung/TicketVerwaltung.h
    Ticketverwaltung/TicketVerwaltung.cpp

    Ticketverwaltung/TicketAutomat.h
    Ticketverwaltung/TicketAutomat.cpp

    Ticketverwaltung/QRScanner.h
    Ticketverwaltung/QRScanner.cpp

    Ticketverwaltung/RoutenPlanung.h
    Ticketverwaltung/RoutenPlanung.cpp
    main.cpp
)