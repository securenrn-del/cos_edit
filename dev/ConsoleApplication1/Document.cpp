#include "Document.h"
#include <cstddef>

// Initialize the document with the given title and an empty line buffer
Document::Document(const std::string& title) : title_(title) {}

// Return the current document title without copying
const std::string& Document::getTitle() const {
    return title_;
}

// Update the document title and mark the document as modified
void Document::setTitle(const std::string& title) {
    title_ = title;
    modified_ = true;
}

// Return a read-only reference to all lines in the document
const std::vector<std::string>& Document::getLines() const {
    return lines_;
}

// Return the total number of lines currently stored
size_t Document::lineCount() const {
    return lines_.size();
}

// Return true if the document has unsaved edits
bool Document::isModified() const {
    return modified_;
}

// Explicitly set or clear the unsaved-changes flag (e.g., after saving/loading)
void Document::setModified(bool modified) {
    modified_ = modified;
}

// Append a new line to the end of the document and flag as modified
void Document::appendLine(const std::string& text) {
    lines_.push_back(text);
    modified_ = true;
}

// Insert a line at the 0-based index (index == lines_.size() inserts at the end)
bool Document::insertLine(size_t index, const std::string& text) {
    if (index > lines_.size()) return false;
    lines_.insert(lines_.begin() + static_cast<std::ptrdiff_t>(index), text);
    modified_ = true;
    return true;
}

// Overwrite the line at the 0-based index with new text
bool Document::editLine(size_t index, const std::string& text) {
    if (index >= lines_.size()) return false;
    lines_[index] = text;
    modified_ = true;
    return true;
}

// Remove the line at the 0-based index and shift subsequent lines up
bool Document::deleteLine(size_t index) {
    if (index >= lines_.size()) return false;
    lines_.erase(lines_.begin() + static_cast<std::ptrdiff_t>(index));
    modified_ = true;
    return true;
}

// Clear all document lines and mark the buffer clean
void Document::clear() {
    lines_.clear();
    modified_ = false;
}