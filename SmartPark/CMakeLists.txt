cmake_minimum_required(VERSION 3.16)

project(SmartPark LANGUAGES CXX)

# Ordnerstruktur:
#   include/  Header der Fachklassen (.h)
#   src/      Quelltexte der Fachklassen (.cpp) und main.cpp
#   tests/    QtTest-Komponententests und Tests des Teams
#   gui/      grafische Oberflaeche (Qt Widgets)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Qt: moc for Q_OBJECT classes (GUI + QtTest classes)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)

# Works with Qt 6 and Qt 5 - whichever is installed in the Qt Creator kit
find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Core Widgets Test)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Core Widgets Test)

# ---------------------------------------------------------------
# Fachklassen (aus dem UML-Klassendiagramm) als eigene Bibliothek.
# So koennen App und Tests dieselben Klassen verwenden.
# ---------------------------------------------------------------
add_library(SmartParkCore STATIC
    include/Ticket.h               src/Ticket.cpp
    include/TicketVerwaltung.h     src/TicketVerwaltung.cpp
    include/TicketAutomat.h        src/TicketAutomat.cpp
    include/QRScanner.h            src/QRScanner.cpp
    include/RoutenPlanung.h        src/RoutenPlanung.cpp
    include/sensor.h               src/sensor.cpp
    include/naeherungssensor.h     src/naeherungssensor.cpp
    include/praesenzsensor.h       src/praesenzsensor.cpp
    include/schranke.h             src/schranke.cpp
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
target_include_directories(SmartParkCore PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(SmartParkCore PUBLIC Qt${QT_VERSION_MAJOR}::Core)

# ---------------------------------------------------------------
# Anwendung
# ---------------------------------------------------------------
add_executable(SmartPark
    src/main.cpp
)
target_link_libraries(SmartPark PRIVATE SmartParkCore)

# ---------------------------------------------------------------
# Grafische Oberflaeche (Qt Widgets)
# ---------------------------------------------------------------
add_executable(SmartParkGui
    gui/gui_main.cpp
    gui/parkhausfenster.h   gui/parkhausfenster.cpp
    gui/grundrisswidget.h   gui/grundrisswidget.cpp
)
target_link_libraries(SmartParkGui PRIVATE SmartParkCore Qt${QT_VERSION_MAJOR}::Widgets)
set_target_properties(SmartParkGui PROPERTIES WIN32_EXECUTABLE ON)

# ---------------------------------------------------------------
# Unit-Tests mit QtTest (ein Testprogramm pro Klasse)
# ---------------------------------------------------------------
enable_testing()

function(smartpark_test name)
    add_executable(${name} tests/${name}.cpp)
    target_link_libraries(${name} PRIVATE SmartParkCore Qt${QT_VERSION_MAJOR}::Test)
    add_test(NAME ${name} COMMAND ${name})
endfunction()

smartpark_test(tst_ticket)
smartpark_test(tst_routenplanung)
smartpark_test(tst_ticketverwaltung)
smartpark_test(tst_ticketautomat)
smartpark_test(tst_qrscanner)

# ---------------------------------------------------------------
# Tests des Teamkollegen (unveraendert uebernommen)
# ---------------------------------------------------------------
add_executable(SmartParkTests
    tests/test_mainPark.cpp
    src/hub.cpp
    src/parkhausverwaltung.cpp
    src/parkplatzverwaltung.cpp
    src/bericht.cpp
    src/berichtverwaltung.cpp
)
target_include_directories(SmartParkTests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)