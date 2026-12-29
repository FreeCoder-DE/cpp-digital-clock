#include <iostream>
#include <chrono>
#include <thread>
#include <iomanip>
#include <ctime>

int main() {
    std::cout << "=== FREECODER-DE DIGITALUHR STARTET ===" << std::endl;

    // Läuft 15 Sekunden live im Sekundentakt
    for (int tick = 1; tick <= 15; tick++) {
        // 1. Aktuelle Systemzeit abrufen
        auto jetzt = std::chrono::system_clock::now();
        std::time_t zeit_roh = std::chrono::system_clock::to_time_t(jetzt);
        std::tm* uhrzeit = std::localtime(&zeit_roh);

        // 2. Deutsche Winterzeit (MEZ = UTC + 1) sauber formatiert ausgeben
        int stunde_mez = (uhrzeit->tm_hour + 1) % 24;

        std::cout << "\rAktuelle Uhrzeit (MEZ): "
                  << std::setfill('0') << std::setw(2) << stunde_mez << ":"
                  << std::setfill('0') << std::setw(2) << uhrzeit->tm_min  << ":"
                  << std::setfill('0') << std::setw(2) << uhrzeit->tm_sec
                  << "  |  Tick #" << tick << std::flush;

        // 3. Genau 1 Sekunde warten
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }

    std::cout << "\n\nUhr-Test beendet!" << std::endl;
    return 0;
}
