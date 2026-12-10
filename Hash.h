#ifndef HASH_H
#define HASH_H

#include <string>
#include <vector>
#include <memory>

class Hash {
public:
    virtual ~Hash() {}
    std::string hashFile(const std::string& path) const;
    virtual std::string getName() const = 0;

protected:
    virtual std::string hashData(const std::vector<unsigned char>& data) const = 0;
};

std::unique_ptr<Hash> makeHash(const std::string& name);

#endif
