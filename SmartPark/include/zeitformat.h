#ifndef ZEITFORMAT_H
#define ZEITFORMAT_H

#include <chrono>
#include <ctime>
#include <string>

inline std::string zeitText(std::chrono::system_clock::time_point zeitpunkt,
                            const char* format = "%d.%m.%Y %H:%M")
{
    const int puffer_laenge = 32;
    const std::time_t zeit = std::chrono::system_clock::to_time_t(zeitpunkt);
    char puffer[puffer_laenge];
    std::strftime(puffer, sizeof(puffer), format, std::localtime(&zeit));
    return puffer;
}

#endif // ZEITFORMAT_H
