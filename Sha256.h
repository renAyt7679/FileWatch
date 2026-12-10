#ifndef SHA256_H
#define SHA256_H

#include "Hash.h"

class Sha256 : public Hash {
public:
    std::string getName() const override;

protected:
    std::string hashData(const std::vector<unsigned char>& data) const override;
};

#endif
