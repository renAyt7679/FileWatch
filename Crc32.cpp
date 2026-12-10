#include "Crc32.h"
#include <cstdint>
#include <sstream>
#include <iomanip>

std::string Crc32::getName() const {
    return "CRC32";
}

std::string Crc32::hashData(const std::vector<unsigned char>& data) const {
    uint32_t crc = 0xFFFFFFFF;

    for (size_t i = 0; i < data.size(); i++) {
        crc ^= data[i];
        for (int bit = 0; bit < 8; bit++) {
            if (crc & 1) {
                crc = (crc >> 1) ^ 0xEDB88320;
            } else {
                crc = crc >> 1;
            }
        }
    }
    crc ^= 0xFFFFFFFF;

    std::ostringstream out;
    out << std::hex << std::setw(8) << std::setfill('0') << crc;
    return out.str();
}
