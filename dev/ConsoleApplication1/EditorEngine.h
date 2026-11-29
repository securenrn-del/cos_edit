#pragma once
#include "Document.h"
#include <string>

class EditorEngine {
private:
    Document* activeDoc_ = nullptr;

public:
    explicit EditorEngine(Document* doc);

    void printDocument() const;
    void appendText(const std::string& line);
    bool replaceLine(size_t oneBasedLine, const std::string& newText);
    bool removeLine(size_t oneBasedLine);
    size_t countWords() const;
};