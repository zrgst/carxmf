#include <exception>
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>  // For å fjerne mellomrom
#include <stdexcept>  // For feilhåndtering
#include <sstream>    // For hex-konvertering
#include <cstdint>
#include <cctype>   // FOr isspace

// Funksjon for konvertering
uint32_t convert_uid_to_arx(std::string hex_uid) {
    // 1. Fjern mellomrom
    hex_uid.erase(std::remove_if(hex_uid.begin(), hex_uid.end(),
                                 [](unsigned char c) { return std::isspace(c);}),
                                 hex_uid.end());

    // 2. Sjekk lengde
    if (hex_uid.length() != 8) {
        throw std::invalid_argument("UID must be 8 hex characters (4 bytes)");
    }

    // 3. Splitt bytes
    std::string b1 = hex_uid.substr(0, 2);
    std::string b2 = hex_uid.substr(2, 2);
    std::string b3 = hex_uid.substr(4, 2);
    std::string b4 = hex_uid.substr(6, 2);

    // 4. Reverser hex koden (Little Endian)
    std::string reverse_hex = b4 + b3 + b2 + b1;

    // 5. Konverter til desimal (u32)
    try {
        unsigned long value = std::stoul(reverse_hex, nullptr, 16);
        return static_cast<uint32_t>(value);
    } catch (...) {
        throw std::runtime_error("Kune ikke tolke hex-verdi");
    }
}

int main(int argc, char* argv[]) {
    // Sjekk om vi fikk et argument å prosessere
    if (argc < 2) {
        std::cerr << "Bruk: " << argv[0] << " <hex_uid>" << std::endl;
        return 1;
    }

    std::string mf_uid = argv[1];

    try {
        uint32_t val = convert_uid_to_arx(mf_uid);
        std::cout << "ARX kortnummer: " << val << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "Feil! " << e.what() << std::endl;
        return 1;
    }

    return 0;

}
