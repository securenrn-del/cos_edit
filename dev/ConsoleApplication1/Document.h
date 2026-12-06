#pragma once
#include <string>
#include <vector>

// Represents an in-memory plain-text document consisting of a title,
// ordered lines of text, and a dirty flag tracking unsaved modifications.
class Document {
private:
    std::string title_;              // Display name or file path of the document
    std::vector<std::string> lines_; // Ordered collection of text lines (0-based)
    bool modified_ = false;          // True when unsaved changes exist

public:
    // Constructs a document with an optional initial title (defaults to "Untitled")
    explicit Document(const std::string& title = "Untitled");

    // Title accessors and mutators
    const std::string& getTitle() const;
    void setTitle(const std::string& title);

    // Line collection and document state queries
    const std::vector<std::string>& getLines() const;
    size_t lineCount() const;
    bool isModified() const;
    void setModified(bool modified);

    // Line mutation methods (all 0-based indexing; return false if index is out of range)
    void appendLine(const std::string& text);
    bool insertLine(size_t index, const std::string& text);
    bool editLine(size_t index, const std::string& text);
    bool deleteLine(size_t index);

    // Removes all lines and resets the modified flag to false
    void clear();
};