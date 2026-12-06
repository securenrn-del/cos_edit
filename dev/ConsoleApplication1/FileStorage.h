#pragma once
#include "Document.h"
#include <string>

// Handles plain-text file persistence (saving and loading) independently
// of the Document data model.
class FileStorage {
public:
    // Write all lines from doc to the specified file path; returns false on I/O failure
    bool saveToFile(const Document& doc, const std::string& filename) const;

    // Read lines from the specified file path into doc, replacing existing contents
    bool loadFromFile(Document& doc, const std::string& filename) const;
};