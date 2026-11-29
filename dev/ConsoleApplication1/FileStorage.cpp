#include "FileStorage.h"
#include <fstream>

bool FileStorage::saveToFile(const Document& doc, const std::string& filename) const {
    std::ofstream out(filename);
    if (!out.is_open()) return false;

    for (const auto& line : doc.getLines()) {
        out << line << "\n";
    }
    return true;
}

bool FileStorage::loadFromFile(Document& doc, const std::string& filename) const {
    std::ifstream in(filename);
    if (!in.is_open()) return false;

    doc.clear();
    doc.setTitle(filename);

    std::string line;
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        doc.appendLine(line);
    }

    doc.setModified(false);
    return true;
}