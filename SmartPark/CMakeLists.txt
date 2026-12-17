
cmake_minimum_required(VERSION 3.16)

project(SmartPark LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Multimedia Test)

add_library(SmartParkCore STATIC
    include/ledfarbe.h
    include/zeitformat.h
    include/Ticket.h               src/Ticket.cpp
    include/TicketVerwaltung.h     src/TicketVerwaltung.cpp
    include/TicketAutomat.h        src/TicketAutomat.cpp
    include/QRScanner.h            src/QRScanner.cpp
    include/RoutenPlanung.h        src/RoutenPlanung.cpp
    include/sensor.h               src/sensor.cpp
    include/naeherungssensor.h     src/naeherungssensor.cpp
    include/praesenzsensor.h       src/praesenzsensor.cpp
    include/schranke.h             src/schranke.cpp
    include/kamera.h               src/kamera.cpp
    include/parkhaus.h             src/parkhaus.cpp
    include/parkhausverwaltung.h   src/parkhausverwaltung.cpp
    include/parkplatzverwaltung.h  src/parkplatzverwaltung.cpp
    include/hub.h                  src/hub.cpp
    include/bericht.h              src/bericht.cpp
    include/berichtverwaltung.h    src/berichtverwaltung.cpp
    include/zahlung.h              src/zahlung.cpp
    include/zahlungsverwaltung.h   src/zahlungsverwaltung.cpp
    include/bezahlautomat.h        src/bezahlautomat.cpp
)

target_include_directories(SmartParkCore PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(SmartParkCore PUBLIC Qt6::Core)

add_executable(SmartPark
    src/main.cpp
)

target_link_libraries(SmartPark PRIVATE SmartParkCore)

add_executable(SmartParkGui
    gui/gui_main.cpp
    gui/parkbetrieb.h       gui/parkbetrieb.cpp
    gui/leitstandfenster.h  gui/leitstandfenster.cpp
    gui/grundrisswidget.h   gui/grundrisswidget.cpp
    gui/zufahrtwidget.h     gui/zufahrtwidget.cpp
    gui/zufahrtfenster.h    gui/zufahrtfenster.cpp
    gui/schrankendetailwidget.h   gui/schrankendetailwidget.cpp
    gui/schrankendetailfenster.h  gui/schrankendetailfenster.cpp
    resources.qrc
)

target_link_libraries(SmartParkGui PRIVATE
    SmartParkCore
    Qt6::Widgets
    Qt6::Multimedia
)

set_target_properties(SmartParkGui PROPERTIES WIN32_EXECUTABLE ON)

enable_testing()

function(smartpark_test name)
    add_executable(${name} tests/${name}.cpp)
    target_link_libraries(${name} PRIVATE SmartParkCore Qt6::Test)
    add_test(NAME ${name} COMMAND ${name})
endfunction()

smartpark_test(tst_ticket)
smartpark_test(tst_routenplanung)
smartpark_test(tst_ticketverwaltung)
smartpark_test(tst_ticketautomat)
smartpark_test(tst_qrscanner)
smartpark_test(tst_kamera)
smartpark_test(tst_hardware)
smartpark_test(tst_parkplatzverwaltung)
smartpark_test(tst_zahlung)
smartpark_test(tst_bezahlautomat)
smartpark_test(tst_berichtverwaltung)
smartpark_test(tst_parkhausverwaltung)
