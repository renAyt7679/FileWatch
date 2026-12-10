#ifndef REGISTRY_H
#define REGISTRY_H

#include "Hash.h"
#include <map>
#include <string>
#include <vector>
#include <memory>

enum class FileState {
    Intact,
    Changed,
    Missing,
    Unknown
};

struct CheckResult {
    std::string path;
    FileState state;
};

class Registry {
public:
    Registry();

    bool addFile(const std::string& path);
    bool removeFile(const std::string& path);
    CheckResult checkFile(const std::string& path) const;
    std::vector<CheckResult> checkAll() const;

    std::vector<std::string> getPaths() const;
    std::string getHash(const std::string& path) const;
    std::string getAlgorithmName() const;
    size_t size() const;

    bool setAlgorithm(const std::string& name);

    bool save(const std::string& fileName) const;
    bool load(const std::string& fileName);

private:
    std::unique_ptr<Hash> algo;
    std::map<std::string, std::string> hashes;
};

#endif
