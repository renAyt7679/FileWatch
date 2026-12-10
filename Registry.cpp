#include "Registry.h"
#include <filesystem>
#include <fstream>
#include <algorithm>

namespace fs = std::filesystem;

Registry::Registry() : algo(makeHash("SHA-256")) {
}

bool Registry::addFile(const std::string& path) {
    if (!fs::is_regular_file(path)) {
        return false;
    }
    hashes[path] = algo->hashFile(path);
    return true;
}

bool Registry::removeFile(const std::string& path) {
    return hashes.erase(path) > 0;
}

CheckResult Registry::checkFile(const std::string& path) const {
    std::map<std::string, std::string>::const_iterator it = hashes.find(path);
    if (it == hashes.end()) {
        return {path, FileState::Unknown};
    }
    if (!fs::is_regular_file(path)) {
        return {path, FileState::Missing};
    }
    if (algo->hashFile(path) == it->second) {
        return {path, FileState::Intact};
    }
    return {path, FileState::Changed};
}

std::vector<CheckResult> Registry::checkAll() const {
    std::vector<CheckResult> results;
    for (std::map<std::string, std::string>::const_iterator it = hashes.begin();
         it != hashes.end(); ++it) {
        results.push_back(checkFile(it->first));
    }
    return results;
}

std::vector<std::string> Registry::getPaths() const {
    std::vector<std::string> paths;
    for (const auto& item : hashes) {
        paths.push_back(item.first);
    }
    std::sort(paths.begin(), paths.end());
    return paths;
}

std::string Registry::getHash(const std::string& path) const {
    std::map<std::string, std::string>::const_iterator it = hashes.find(path);
    if (it == hashes.end()) {
        return "";
    }
    return it->second;
}

std::string Registry::getAlgorithmName() const {
    return algo->getName();
}

size_t Registry::size() const {
    return hashes.size();
}

bool Registry::setAlgorithm(const std::string& name) {
    std::unique_ptr<Hash> newAlgo = makeHash(name);
    if (!newAlgo) {
        return false;
    }
    algo = std::move(newAlgo);
    for (auto& item : hashes) {
        if (fs::is_regular_file(item.first)) {
            item.second = algo->hashFile(item.first);
        }
    }
    return true;
}

bool Registry::save(const std::string& fileName) const {
    std::ofstream out(fileName);
    if (!out) {
        return false;
    }
    out << algo->getName() << "\n";
    for (const auto& item : hashes) {
        out << item.second << "\t" << item.first << "\n";
    }
    return true;
}

bool Registry::load(const std::string& fileName) {
    std::ifstream in(fileName);
    if (!in) {
        return false;
    }

    std::string algorithm;
    std::getline(in, algorithm);
    std::unique_ptr<Hash> newAlgo = makeHash(algorithm);
    if (!newAlgo) {
        return false;
    }

    std::map<std::string, std::string> loaded;
    std::string line;
    while (std::getline(in, line)) {
        size_t tab = line.find('\t');
        if (tab == std::string::npos) {
            continue;
        }
        loaded[line.substr(tab + 1)] = line.substr(0, tab);
    }

    algo = std::move(newAlgo);
    hashes = loaded;
    return true;
}
