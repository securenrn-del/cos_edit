#include "FileStorage.h"
#include <fstream>

// Serialize each line in doc to a plain-text file separated by '\n'
bool FileStorage::saveToFile(const Document& doc, const std::string& filename) const {
    std::ofstream out(filename);
    if (!out.is_open()) return false;

    for (const auto& line : doc.getLines()) {
        out << line << "\n";
    }
    return true;
}

// Load a plain-text file line-by-line into doc, stripping trailing '\r' for CRLF compatibility
bool FileStorage::loadFromFile(Document& doc, const std::string& filename) const {
    std::ifstream in(filename);
    if (!in.is_open()) return false;

    // Reset the target document and adopt the loaded filename as its title
    doc.clear();
    doc.setTitle(filename);

    std::string line;
    while (std::getline(in, line)) {
        // Strip Windows carriage return if present so internal lines store clean text
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        doc.appendLine(line);
    }

    // Freshly loaded file has no unsaved changes
    doc.setModified(false);
    return true;
}