#pragma once
#include "Document.h"
#include <string>
#include <vector>

// Coordinates editing operations, search/replace, undo history, document statistics,
// and console rendering on a non-owning pointer to the active Document.
class EditorEngine {
private:
    Document* activeDoc_ = nullptr;                     // Non-owning pointer to the active document
    std::vector<std::vector<std::string>> undoStack_;    // Snapshots of document lines prior to edits

    // Push current document lines onto the undo stack before a mutating edit
    void pushUndoSnapshot();

    // Case-folding helper for case-insensitive search and replacement
    static std::string toLowerCopy(const std::string& text);

public:
    // Bind the engine to a target Document instance
    explicit EditorEngine(Document* doc);

    // Render the document header, statistics, and 1-based numbered lines to stdout
    void printDocument() const;

    // Undo history operations
    bool canUndo() const;
    bool undo();
    void clearUndoHistory();

    // Line-level editing operations (accept 1-based user line numbers)
    void appendText(const std::string& line);
    bool insertAtLine(size_t oneBasedLine, const std::string& text);
    bool replaceLine(size_t oneBasedLine, const std::string& newText);
    bool removeLine(size_t oneBasedLine);

    // Search and global replacement across all lines in the active document
    void searchText(const std::string& query, bool caseSensitive = true) const;
    size_t replaceAllText(const std::string& target, const std::string& replacement, bool caseSensitive = true);

    // Document statistics helpers
    size_t countWords() const;
    size_t countCharacters() const;
};