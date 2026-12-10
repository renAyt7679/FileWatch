#ifndef CRC32_H
#define CRC32_H

#include "Hash.h"

class Crc32 : public Hash {
public:
    std::string getName() const override;

protected:
    std::string hashData(const std::vector<unsigned char>& data) const override;
};

#endif
