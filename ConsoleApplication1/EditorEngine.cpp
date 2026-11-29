#include "EditorEngine.h"
#include <iostream>
#include <sstream>

EditorEngine::EditorEngine(Document* doc) : activeDoc_(doc) {}

void EditorEngine::printDocument() const {
    if (!activeDoc_) return;

    std::cout << "\n--- " << activeDoc_->getTitle()
        << (activeDoc_->isModified() ? " *" : "")
        << " (" << activeDoc_->lineCount() << " lines, "
        << countWords() << " words) ---\n";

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

bool EditorEngine::replaceLine(size_t oneBasedLine, const std::string& newText) {
    if (!activeDoc_ || oneBasedLine == 0) return false;
    return activeDoc_->editLine(oneBasedLine - 1, newText);
}

bool EditorEngine::removeLine(size_t oneBasedLine) {
    if (!activeDoc_ || oneBasedLine == 0) return false;
    return activeDoc_->deleteLine(oneBasedLine - 1);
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