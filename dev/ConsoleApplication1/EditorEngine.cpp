#include "EditorEngine.h"
#include <cctype>
#include <iostream>
#include <sstream>

// Store the non-owning pointer to the active Document
EditorEngine::EditorEngine(Document* doc) : activeDoc_(doc) {}

// Return a lowercase copy of text for case-insensitive matching
std::string EditorEngine::toLowerCopy(const std::string& text) {
    std::string lower;
    lower.reserve(text.size());
    for (unsigned char ch : text) {
        lower.push_back(static_cast<char>(std::tolower(ch)));
    }
    return lower;
}

// Save a copy of the current lines before applying a mutation
void EditorEngine::pushUndoSnapshot() {
    if (!activeDoc_) return;
    undoStack_.push_back(activeDoc_->getLines());
}

bool EditorEngine::canUndo() const {
    return activeDoc_ != nullptr && !undoStack_.empty();
}

// Restore the most recent line snapshot from undoStack_
bool EditorEngine::undo() {
    if (!canUndo()) return false;

    std::vector<std::string> previousLines = std::move(undoStack_.back());
    undoStack_.pop_back();

    activeDoc_->clear();
    for (const auto& line : previousLines) {
        activeDoc_->appendLine(line);
    }
    activeDoc_->setModified(true);
    return true;
}

void EditorEngine::clearUndoHistory() {
    undoStack_.clear();
}

// Display the document title, dirty indicator (*), stats, and numbered lines
void EditorEngine::printDocument() const {
    if (!activeDoc_) return;

    std::cout << "\n--- " << activeDoc_->getTitle()
        << (activeDoc_->isModified() ? " *" : "")
        << " (" << activeDoc_->lineCount() << " lines, "
        << countWords() << " words, "
        << countCharacters() << " chars) ---\n";

    const auto& lines = activeDoc_->getLines();
    if (lines.empty()) {
        std::cout << "[Document is empty]\n";
        return;
    }

    // Print each line with a 1-based line number prefix
    for (size_t i = 0; i < lines.size(); ++i) {
        std::cout << (i + 1) << " | " << lines[i] << "\n";
    }
}

// Append a line of text to the end of the active document
void EditorEngine::appendText(const std::string& line) {
    if (!activeDoc_) return;
    pushUndoSnapshot();
    activeDoc_->appendLine(line);
}

// Convert a 1-based line position (1 to lineCount + 1) to 0-based and insert text
bool EditorEngine::insertAtLine(size_t oneBasedLine, const std::string& text) {
    if (!activeDoc_ || oneBasedLine == 0 || oneBasedLine > activeDoc_->lineCount() + 1) {
        return false;
    }
    pushUndoSnapshot();
    if (!activeDoc_->insertLine(oneBasedLine - 1, text)) {
        undoStack_.pop_back();
        return false;
    }
    return true;
}

// Convert a 1-based line number to 0-based and replace that line's text
bool EditorEngine::replaceLine(size_t oneBasedLine, const std::string& newText) {
    if (!activeDoc_ || oneBasedLine == 0) return false;
    pushUndoSnapshot();
    if (!activeDoc_->editLine(oneBasedLine - 1, newText)) {
        undoStack_.pop_back();
        return false;
    }
    return true;
}

// Convert a 1-based line number to 0-based and delete that line
bool EditorEngine::removeLine(size_t oneBasedLine) {
    if (!activeDoc_ || oneBasedLine == 0) return false;
    pushUndoSnapshot();
    if (!activeDoc_->deleteLine(oneBasedLine - 1)) {
        undoStack_.pop_back();
        return false;
    }
    return true;
}

// Search every line for a substring match (case-sensitive or case-insensitive)
void EditorEngine::searchText(const std::string& query, bool caseSensitive) const {
    if (!activeDoc_) return;
    if (query.empty()) {
        std::cout << "Search term cannot be empty.\n";
        return;
    }

    const auto& lines = activeDoc_->getLines();
    const std::string needle = caseSensitive ? query : toLowerCopy(query);
    size_t matchCount = 0;

    for (size_t i = 0; i < lines.size(); ++i) {
        const std::string haystack = caseSensitive ? lines[i] : toLowerCopy(lines[i]);
        if (haystack.find(needle) != std::string::npos) {
            std::cout << "Line " << (i + 1) << ": " << lines[i] << "\n";
            ++matchCount;
        }
    }

    if (matchCount == 0) {
        std::cout << "No matches found for \"" << query << "\".\n";
    }
    else {
        std::cout << "Found " << matchCount << " matching line(s).\n";
    }
}

// Replace all occurrences of target with replacement across every line;
// returns the total number of replacements performed
size_t EditorEngine::replaceAllText(const std::string& target, const std::string& replacement, bool caseSensitive) {
    if (!activeDoc_ || target.empty()) return 0;

    const std::string needle = caseSensitive ? target : toLowerCopy(target);
    const std::string foldedReplacement = caseSensitive ? replacement : toLowerCopy(replacement);
    size_t replacements = 0;
    bool snapshotSaved = false;
    const size_t totalLines = activeDoc_->lineCount();

    for (size_t i = 0; i < totalLines; ++i) {
        std::string line = activeDoc_->getLines()[i];
        std::string searchLine = caseSensitive ? line : toLowerCopy(line);
        size_t pos = 0;
        bool lineChanged = false;

        // Advance pos past each replacement to avoid infinite loops when replacement contains target
        while ((pos = searchLine.find(needle, pos)) != std::string::npos) {
            if (!snapshotSaved) {
                pushUndoSnapshot();
                snapshotSaved = true;
            }
            line.replace(pos, needle.length(), replacement);
            searchLine.replace(pos, needle.length(), foldedReplacement);
            pos += replacement.length();
            ++replacements;
            lineChanged = true;
        }

        // Persist updated line back into the Document only if a match was replaced
        if (lineChanged) {
            activeDoc_->editLine(i, line);
        }
    }
    return replacements;
}

// Count whitespace-delimited words across all lines in the active document
size_t EditorEngine::countWords() const {
    if (!activeDoc_) return 0;

    size_t words = 0;
    for (const auto& line : activeDoc_->getLines()) {
        std::istringstream iss(line);
        std::string token;
        while (iss >> token) {
            ++words;
        }
    }
    return words;
}

// Sum the character length of every line (excluding newline delimiters)
size_t EditorEngine::countCharacters() const {
    if (!activeDoc_) return 0;

    size_t chars = 0;
    for (const auto& line : activeDoc_->getLines()) {
        chars += line.length();
    }
    return chars;
}
