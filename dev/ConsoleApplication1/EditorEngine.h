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
    bool insertAtLine(size_t oneBasedLine, const std::string& text);
    bool replaceLine(size_t oneBasedLine, const std::string& newText);
    bool removeLine(size_t oneBasedLine);
    void searchText(const std::string& query) const;
    size_t replaceAllText(const std::string& target, const std::string& replacement);
    size_t countWords() const;
    size_t countCharacters() const;
};