#include "FileStorage.h"
#include <fstream>
#include <vector>

// Serialize each line in doc to a plain-text file separated by '\n'
bool FileStorage::saveToFile(const Document& doc, const std::string& filename) const {
    if (filename.empty()) return false;

    std::ofstream out(filename);
    if (!out.is_open()) return false;

    for (const auto& line : doc.getLines()) {
        out << line << "\n";
        if (!out) return false;
    }

    out.flush();
    return out.good();
}

// Load a plain-text file line-by-line into doc, stripping trailing '\r' for CRLF compatibility
bool FileStorage::loadFromFile(Document& doc, const std::string& filename) const {
    if (filename.empty()) return false;

    std::ifstream in(filename);
    if (!in.is_open()) return false;

    // Read into a temporary buffer first so a read error never wipes the active document
    std::vector<std::string> tempLines;
    std::string line;
    while (std::getline(in, line)) {
        // Strip Windows carriage return if present so internal lines store clean text
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        tempLines.push_back(std::move(line));
    }

    if (in.bad()) return false;

    // Reset the target document and adopt the loaded filename as its title
    doc.clear();
    doc.setTitle(filename);
    for (const auto& loadedLine : tempLines) {
        doc.appendLine(loadedLine);
    }

    // Freshly loaded file has no unsaved changes
    doc.setModified(false);
    return true;
}
