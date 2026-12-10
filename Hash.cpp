#include "Hash.h"
#include "Sha256.h"
#include "Crc32.h"
#include <fstream>
#include <iterator>
#include <stdexcept>

std::string Hash::hashFile(const std::string& path) const {
    std::ifstream in(path, std::ios::binary);
    if (!in) {
        throw std::runtime_error("Не вдалося відкрити файл: " + path);
    }
    std::vector<unsigned char> data((std::istreambuf_iterator<char>(in)),
                                    std::istreambuf_iterator<char>());
    return hashData(data);
}

std::unique_ptr<Hash> makeHash(const std::string& name) {
    if (name == "SHA-256") {
        return std::unique_ptr<Hash>(new Sha256());
    }
    if (name == "CRC32") {
        return std::unique_ptr<Hash>(new Crc32());
    }
    return nullptr;
}
