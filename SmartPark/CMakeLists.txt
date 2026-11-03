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
)