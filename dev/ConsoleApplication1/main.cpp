#include "Document.h"
#include "EditorEngine.h"
#include "FileStorage.h"
#include <iostream>
#include <stdexcept>
#include <string>

namespace {
    // Prompt repeatedly until the user enters a valid integer within [minVal, maxVal].
    // Uses std::getline + std::stoi inside try/catch to avoid stream-state infinite loops.
    int readInt(const std::string& prompt, int minVal, int maxVal) {
        while (true) {
            std::cout << prompt;
            std::string input;
            if (!std::getline(std::cin, input)) {
                return minVal; // Graceful fallback on EOF / closed input stream
            }

            try {
                size_t parsedChars = 0;
                int val = std::stoi(input, &parsedChars);

                // Reject trailing non-numeric characters (e.g., "12abc") and out-of-bounds values
                if (parsedChars != input.size() || val < minVal || val > maxVal) {
                    std::cout << "Enter a number between " << minVal << " and " << maxVal << ".\n";
                    continue;
                }
                return val;
            }
            catch (const std::invalid_argument&) {
                std::cout << "Invalid number. Enter a value between " << minVal << " and " << maxVal << ".\n";
            }
            catch (const std::out_of_range&) {
                std::cout << "Number out of range. Enter a value between " << minVal << " and " << maxVal << ".\n";
            }
        }
    }

    // Warn the user if unsaved edits exist before discarding, loading over, or exiting
    bool confirmDiscardChanges(const Document& doc) {
        if (!doc.isModified()) return true;
        std::cout << "Unsaved changes in '" << doc.getTitle() << "'. Discard changes? (y/n): ";
        std::string response;
        std::getline(std::cin, response);
        return !response.empty() && (response[0] == 'y' || response[0] == 'Y');
    }
} // namespace

int main() {
    // Initialize the core document, editor engine, and file persistence handler
    Document doc("Draft_01");
    EditorEngine editor(&doc);
    FileStorage storage;
    bool running = true;

    // Main text-based console menu loop
    while (running) {
        std::cout << "\n=== CONSOLE WORD PROCESSOR ===\n";
        std::cout << "1. View Document\n";
        std::cout << "2. Append Line\n";
        std::cout << "3. Insert Line\n";
        std::cout << "4. Edit Line\n";
        std::cout << "5. Delete Line\n";
        std::cout << "6. Search Text\n";
        std::cout << "7. Replace Text\n";
        std::cout << "8. Rename Document\n";
        std::cout << "9. New Document\n";
        std::cout << "10. Save to File\n";
        std::cout << "11. Load from File\n";
        std::cout << "12. Exit\n";

        int choice = readInt("Choice: ", 1, 12);

        if (choice == 1) {
            // Print document title, dirty indicator, line/word/char counts, and numbered lines
            editor.printDocument();
        }
        else if (choice == 2) {
            // Append a new line to the bottom of the document
            std::string text;
            std::cout << "Text: ";
            std::getline(std::cin, text);
            editor.appendText(text);
        }
        else if (choice == 3) {
            // Insert a new line at any valid 1-based position (1 through lineCount + 1)
            int maxInsertLine = static_cast<int>(doc.lineCount()) + 1;
            int lineNum = readInt("Insert at line # (1-" + std::to_string(maxInsertLine) + "): ", 1, maxInsertLine);
            std::string text;
            std::cout << "Text to insert: ";
            std::getline(std::cin, text);
            if (!editor.insertAtLine(static_cast<size_t>(lineNum), text)) {
                std::cout << "Could not insert line.\n";
            }
        }
        else if (choice == 4) {
            // Replace the contents of an existing 1-based line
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
        else if (choice == 5) {
            // Remove an existing 1-based line from the document
            if (doc.lineCount() == 0) {
                std::cout << "No lines to delete.\n";
                continue;
            }
            int lineNum = readInt("Line # to delete: ", 1, static_cast<int>(doc.lineCount()));
            editor.removeLine(static_cast<size_t>(lineNum));
        }
        else if (choice == 6) {
            // Search for a substring across all lines and print matching line numbers
            if (doc.lineCount() == 0) {
                std::cout << "Document is empty.\n";
                continue;
            }
            std::string query;
            std::cout << "Search for: ";
            std::getline(std::cin, query);
            editor.searchText(query);
        }
        else if (choice == 7) {
            // Replace all occurrences of target text with replacement text
            if (doc.lineCount() == 0) {
                std::cout << "Document is empty.\n";
                continue;
            }
            std::string target;
            std::string replacement;
            std::cout << "Text to replace: ";
            std::getline(std::cin, target);
            if (target.empty()) {
                std::cout << "Target text cannot be empty.\n";
                continue;
            }
            std::cout << "Replace with: ";
            std::getline(std::cin, replacement);
            size_t count = editor.replaceAllText(target, replacement);
            std::cout << "Replaced " << count << " occurrence(s).\n";
        }
        else if (choice == 8) {
            // Rename the active document without clearing its lines
            std::string title;
            std::cout << "New title: ";
            std::getline(std::cin, title);
            if (!title.empty()) doc.setTitle(title);
        }
        else if (choice == 9) {
            // Clear the document and start fresh after confirming unsaved changes
            if (!confirmDiscardChanges(doc)) continue;
            std::string title;
            std::cout << "New document title (leave blank for Untitled): ";
            std::getline(std::cin, title);
            doc.clear();
            doc.setTitle(title.empty() ? "Untitled" : title);
            doc.setModified(false); // Reset dirty flag set by setTitle()
            std::cout << "Started new document '" << doc.getTitle() << "'.\n";
        }
        else if (choice == 10) {
            // Save the document to disk and clear the unsaved-changes flag on success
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
        else if (choice == 11) {
            // Load a text file from disk after confirming unsaved changes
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
        else if (choice == 12) {
            // Confirm unsaved changes before exiting the application loop
            if (!confirmDiscardChanges(doc)) continue;
            running = false;
            std::cout << "Goodbye.\n";
        }
    }
    return 0;
}