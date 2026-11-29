#pragma once
#include "Document.h"
#include <string>

class FileStorage {
public:
    bool saveToFile(const Document& doc, const std::string& filename) const;
    bool loadFromFile(Document& doc, const std::string& filename) const;
};