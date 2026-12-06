#include "EditorEngine.h"
#include <iostream>
#include <sstream>

EditorEngine::EditorEngine(Document* doc) : activeDoc_(doc) {}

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

    for (size_t i = 0; i < lines.size(); ++i) {
        std::cout << (i + 1) << " | " << lines[i] << "\n";
    }
}

void EditorEngine::appendText(const std::string& line) {
    if (activeDoc_) {
        activeDoc_->appendLine(line);
    }
}

bool EditorEngine::insertAtLine(size_t oneBasedLine, const std::string& text) {
    if (!activeDoc_ || oneBasedLine == 0 || oneBasedLine > activeDoc_->lineCount() + 1) {
        return false;
    }
    return activeDoc_->insertLine(oneBasedLine - 1, text);
}

bool EditorEngine::replaceLine(size_t oneBasedLine, const std::string& newText) {
    if (!activeDoc_ || oneBasedLine == 0) return false;
    return activeDoc_->editLine(oneBasedLine - 1, newText);
}

bool EditorEngine::removeLine(size_t oneBasedLine) {
    if (!activeDoc_ || oneBasedLine == 0) return false;
    return activeDoc_->deleteLine(oneBasedLine - 1);
}

void EditorEngine::searchText(const std::string& query) const {
    if (!activeDoc_) return;
    if (query.empty()) {
        std::cout << "Search term cannot be empty.\n";
        return;
    }

    const auto& lines = activeDoc_->getLines();
    size_t matchCount = 0;
    for (size_t i = 0; i < lines.size(); ++i) {
        if (lines[i].find(query) != std::string::npos) {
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

size_t EditorEngine::replaceAllText(const std::string& target, const std::string& replacement) {
    if (!activeDoc_ || target.empty()) return 0;

    size_t replacements = 0;
    const size_t totalLines = activeDoc_->lineCount();
    for (size_t i = 0; i < totalLines; ++i) {
        std::string line = activeDoc_->getLines()[i];
        size_t pos = 0;
        bool lineChanged = false;

        while ((pos = line.find(target, pos)) != std::string::npos) {
            line.replace(pos, target.length(), replacement);
            pos += replacement.length();
            ++replacements;
            lineChanged = true;
        }

        if (lineChanged) {
            activeDoc_->editLine(i, line);
        }
    }
    return replacements;
}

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

size_t EditorEngine::countCharacters() const {
    if (!activeDoc_) return 0;

    size_t chars = 0;
    for (const auto& line : activeDoc_->getLines()) {
        chars += line.length();
    }
    return chars;
}