#include "Document.h"
#include "EditorEngine.h"
#include "FileStorage.h"
#include <iostream>
#include <limits>
#include <string>

namespace {
    int readInt(const std::string& prompt, int minVal, int maxVal) {
        while (true) {
            std::cout << prompt;
            int val;
            if (std::cin >> val && val >= minVal && val <= maxVal) {
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                return val;
            }
            std::cout << "Enter a number between " << minVal << " and " << maxVal << ".\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }

    bool confirmDiscardChanges(const Document& doc) {
        if (!doc.isModified()) return true;
        std::cout << "Unsaved changes in '" << doc.getTitle() << "'. Discard changes? (y/n): ";
        std::string response;
        std::getline(std::cin, response);
        return !response.empty() && (response[0] == 'y' || response[0] == 'Y');
    }
} // namespace

int main() {
    Document doc("Draft_01");
    EditorEngine editor(&doc);
    FileStorage storage;
    bool running = true;

    while (running) {
        std::cout << "\n=== CONSOLE WORD PROCESSOR ===\n";
        std::cout << "1. View Document\n";
        std::cout << "2. Append Line\n";
        std::cout << "3. Edit Line\n";
        std::cout << "4. Delete Line\n";
        std::cout << "5. Rename Document\n";
        std::cout << "6. Save to File\n";
        std::cout << "7. Load from File\n";
        std::cout << "8. Exit\n";

        int choice = readInt("Choice: ", 1, 8);
        if (choice == 1) {
            editor.printDocument();
        }
        else if (choice == 2) {
            std::string text;
            std::cout << "Text: ";
            std::getline(std::cin, text);
            editor.appendText(text);
        }
        else if (choice == 3) {
            if (doc.lineCount() == 0) {
                std::cout << "No lines to edit.\n";
                continue;
            }
            int lineNum = readInt("Line # to edit: ", 1, static_cast<int>(doc.lineCount()));
            std::string text;
            std::cout << "New text: ";
            std::getline(std::cin, text);
            editor.replaceLine(static_cast<size_t>(lineNum), text);
        }
        else if (choice == 4) {
            if (doc.lineCount() == 0) {
                std::cout << "No lines to delete.\n";
                continue;
            }
            int lineNum = readInt("Line # to delete: ", 1, static_cast<int>(doc.lineCount()));
            editor.removeLine(static_cast<size_t>(lineNum));
        }
        else if (choice == 5) {
            std::string title;
            std::cout << "New title: ";
            std::getline(std::cin, title);
            if (!title.empty()) doc.setTitle(title);
        }
        else if (choice == 6) {
            std::string file;
            std::cout << "Filename (e.g., notes.txt): ";
            std::getline(std::cin, file);
            if (!file.empty() && storage.saveToFile(doc, file)) {
                doc.setModified(false);
                std::cout << "Saved to " << file << ".\n";
            }
            else {
                std::cout << "Could not save file.\n";
            }
        }
        else if (choice == 7) {
            if (!confirmDiscardChanges(doc)) continue;
            std::string file;
            std::cout << "Filename to load: ";
            std::getline(std::cin, file);
            if (!file.empty() && storage.loadFromFile(doc, file)) {
                std::cout << "Loaded " << file << ".\n";
            }
            else {
                std::cout << "File not found or unreadable.\n";
            }
        }
        else if (choice == 8) {
            if (!confirmDiscardChanges(doc)) continue;
            running = false;
            std::cout << "Goodbye.\n";
        }
    }
    return 0;
}