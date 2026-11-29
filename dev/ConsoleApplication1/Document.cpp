#include "Document.h"
#include <cstddef>

Document::Document(const std::string& title) : title_(title) {}

const std::string& Document::getTitle() const {
    return title_;
}

void Document::setTitle(const std::string& title) {
    title_ = title;
    modified_ = true;
}

const std::vector<std::string>& Document::getLines() const {
    return lines_;
}

size_t Document::lineCount() const {
    return lines_.size();
}

bool Document::isModified() const {
    return modified_;
}

void Document::setModified(bool modified) {
    modified_ = modified;
}

void Document::appendLine(const std::string& text) {
    lines_.push_back(text);
    modified_ = true;
}

bool Document::insertLine(size_t index, const std::string& text) {
    if (index > lines_.size()) return false;
    lines_.insert(lines_.begin() + static_cast<std::ptrdiff_t>(index), text);
    modified_ = true;
    return true;
}

bool Document::editLine(size_t index, const std::string& text) {
    if (index >= lines_.size()) return false;
    lines_[index] = text;
    modified_ = true;
    return true;
}

bool Document::deleteLine(size_t index) {
    if (index >= lines_.size()) return false;
    lines_.erase(lines_.begin() + static_cast<std::ptrdiff_t>(index));
    modified_ = true;
    return true;
}

void Document::clear() {
    lines_.clear();
    modified_ = false;
}