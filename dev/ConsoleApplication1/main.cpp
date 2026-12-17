#include "Document.h"
#include "EditorEngine.h"
#include "FileStorage.h"
#include <cctype>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>

namespace {

    // Trim leading and trailing whitespace so inputs like " y " or " 1 " are accepted cleanly
    std::string trimWhitespace(const std::string& str) {
        size_t start = 0;
        while (start < str.size() && std::isspace(static_cast<unsigned char>(str[start]))) {
            ++start;
        }
        size_t end = str.size();
        while (end > start && std::isspace(static_cast<unsigned char>(str[end - 1]))) {
            --end;
        }
        return str.substr(start, end - start);
    }

    // Read a line of text safely from std::cin; returns false on EOF
    bool readLineSafe(const std::string& prompt, std::string& outLine) {
        std::cout << prompt;
        if (!std::getline(std::cin, outLine)) {
            return false;
        }
        return true;
    }

    // Read a non-empty line of text, re-prompting if the user presses Enter on blank input
    bool readNonEmptyLine(const std::string& prompt, std::string& outLine) {
        while (true) {
            if (!readLineSafe(prompt, outLine)) {
                return false;
            }
            if (!outLine.empty()) {
                return true;
            }
            std::cout << "Input cannot be empty.\n";
        }
    }

    // Validate integer menu and line-number inputs using std::getline + std::stoi inside try/catch
    int readInt(const std::string& prompt, int minVal, int maxVal) {
        while (true) {
            std::cout << prompt;
            std::string rawInput;
            if (!std::getline(std::cin, rawInput)) {
                return maxVal;
            }

            std::string input = trimWhitespace(rawInput);
            if (input.empty()) {
                std::cout << "Invalid input. Please enter a valid number.\n";
                continue;
            }

            try {
                size_t processed = 0;
                int value = std::stoi(input, &processed);

                // Reject trailing junk characters like "12abc" or decimal inputs like "3.5"
                if (processed != input.size()) {
                    std::cout << "Invalid number. Enter digits only (" << minVal << "-" << maxVal << ").\n";
                    continue;
                }

                if (value < minVal || value > maxVal) {
                    std::cout << "Out of range. Enter a number between " << minVal << " and " << maxVal << ".\n";
                    continue;
                }

                return value;
            }
            catch (const std::invalid_argument&) {
                std::cout << "Invalid input. Please enter a valid number.\n";
            }
            catch (const std::out_of_range&) {
                std::cout << "Number is too large or too small.\n";
            }
        }
    }

    // Prompt repeatedly until the user enters y/yes or n/no
    bool readYesNo(const std::string& prompt) {
        while (true) {
            std::string rawInput;
            if (!readLineSafe(prompt, rawInput)) {
                return false;
            }
            std::string input = trimWhitespace(rawInput);
            if (input == "y" || input == "Y" || input == "yes" || input == "YES") {
                return true;
            }
            if (input == "n" || input == "N" || input == "no" || input == "NO") {
                return false;
            }
            std::cout << "Please enter 'y' or 'n'.\n";
        }
    }

    // Warn the user if unsaved edits exist before discarding, loading over, or exiting
    bool confirmDiscardChanges(const Document& doc) {
        if (!doc.isModified()) {
            return true;
        }
        return readYesNo("Unsaved changes in '" + doc.getTitle() + "'. Discard changes? (y/n): ");
    }

    // Print the main console menu
    void printMenu(const EditorEngine& editor) {
        std::cout << "\n=== NrN EDiT (Console Word Processor) ===\n"
            << "1.  Append Line\n"
            << "2.  Insert Line at Position\n"
            << "3.  Edit Line\n"
            << "4.  Delete Line\n"
            << "5.  Search Text\n"
            << "6.  Replace All Text\n"
            << "7.  Undo Last Edit" << (editor.canUndo() ? "" : " (unavailable)") << "\n"
            << "8.  Rename Document\n"
            << "9.  New Document\n"
            << "10. Save Document (.txt)\n"
            << "11. Load Document (.txt)\n"
            << "12. Exit\n";
    }

} // namespace

int main() {
    Document doc("Untitled");
    EditorEngine editor(&doc);
    FileStorage storage;

    bool running = true;
    while (running) {
        editor.printDocument();
        printMenu(editor);

        int choice = readInt("Choice (1-12): ", 1, 12);

        switch (choice) {
        case 1: { // Append Line
            std::string line;
            if (readLineSafe("Enter line to append: ", line)) {
                editor.appendText(line);
                std::cout << "Line appended.\n";
            }
            break;
        }

        case 2: { // Insert Line at Position
            size_t maxPos = doc.lineCount() + 1;
            if (maxPos > static_cast<size_t>(std::numeric_limits<int>::max())) {
                std::cout << "Document has reached maximum addressable line count.\n";
                break;
            }

            int pos = readInt("Insert at line (1-" + std::to_string(maxPos) + "): ", 1, static_cast<int>(maxPos));
            std::string text;
            if (readLineSafe("Enter line text: ", text)) {
                if (editor.insertAtLine(static_cast<size_t>(pos), text)) {
                    std::cout << "Inserted at line " << pos << ".\n";
                }
                else {
                    std::cout << "Failed to insert at line " << pos << ".\n";
                }
            }
            break;
        }

        case 3: { // Edit Line
            if (doc.lineCount() == 0) {
                std::cout << "Document is empty. Nothing to edit.\n";
                break;
            }
            if (doc.lineCount() > static_cast<size_t>(std::numeric_limits<int>::max())) {
                std::cout << "Document has reached maximum addressable line count.\n";
                break;
            }

            int maxLine = static_cast<int>(doc.lineCount());
            int lineNum = readInt("Line number to edit (1-" + std::to_string(maxLine) + "): ", 1, maxLine);
            std::string newText;
            if (readLineSafe("Enter new text: ", newText)) {
                if (editor.replaceLine(static_cast<size_t>(lineNum), newText)) {
                    std::cout << "Line " << lineNum << " updated.\n";
                }
                else {
                    std::cout << "Failed to update line " << lineNum << ".\n";
                }
            }
            break;
        }

        case 4: { // Delete Line
            if (doc.lineCount() == 0) {
                std::cout << "Document is empty. Nothing to delete.\n";
                break;
            }
            if (doc.lineCount() > static_cast<size_t>(std::numeric_limits<int>::max())) {
                std::cout << "Document has reached maximum addressable line count.\n";
                break;
            }

            int maxLine = static_cast<int>(doc.lineCount());
            int lineNum = readInt("Line number to delete (1-" + std::to_string(maxLine) + "): ", 1, maxLine);
            if (editor.removeLine(static_cast<size_t>(lineNum))) {
                std::cout << "Line " << lineNum << " deleted.\n";
            }
            else {
                std::cout << "Failed to delete line " << lineNum << ".\n";
            }
            break;
        }

        case 5: { // Search Text
            if (doc.lineCount() == 0) {
                std::cout << "Document is empty. Nothing to search.\n";
                break;
            }

            std::string query;
            if (readNonEmptyLine("Search for: ", query)) {
                bool caseSensitive = readYesNo("Case-sensitive search? (y/n): ");
                editor.searchText(query, caseSensitive);
            }
            break;
        }

        case 6: { // Replace All Text
            if (doc.lineCount() == 0) {
                std::cout << "Document is empty. Nothing to replace.\n";
                break;
            }

            std::string target;
            if (!readNonEmptyLine("Text to replace: ", target)) {
                break;
            }

            std::string replacement;
            if (!readLineSafe("Replace with: ", replacement)) {
                break;
            }

            bool caseSensitive = readYesNo("Case-sensitive replace? (y/n): ");
            size_t count = editor.replaceAllText(target, replacement, caseSensitive);
            std::cout << "Replaced " << count << " occurrence(s).\n";
            break;
        }

        case 7: { // Undo Last Edit
            if (editor.undo()) {
                std::cout << "Last edit undone.\n";
            }
            else {
                std::cout << "Nothing to undo.\n";
            }
            break;
        }

        case 8: { // Rename Document
            std::string newTitle;
            if (readNonEmptyLine("Enter new document title: ", newTitle)) {
                doc.setTitle(newTitle);
                std::cout << "Document renamed to '" << doc.getTitle() << "'.\n";
            }
            break;
        }

        case 9: { // New Document
            if (!confirmDiscardChanges(doc)) {
                break;
            }

            std::string title;
            if (readLineSafe("New document title (leave blank for 'Untitled'): ", title)) {
                doc.clear();
                doc.setTitle(title.empty() ? "Untitled" : title);
                doc.setModified(false);
                editor.clearUndoHistory();
                std::cout << "Started new document '" << doc.getTitle() << "'.\n";
            }
            break;
        }

        case 10: { // Save Document (.txt)
            std::string path;
            if (readNonEmptyLine("File path to save (.txt): ", path)) {
                if (storage.saveToFile(doc, path)) {
                    doc.setModified(false);
                    std::cout << "Saved to '" << path << "'.\n";
                }
                else {
                    std::cout << "Error: Could not save file to '" << path << "'.\n";
                }
            }
            break;
        }

        case 11: { // Load Document (.txt)
            if (!confirmDiscardChanges(doc)) {
                break;
            }

            std::string path;
            if (readNonEmptyLine("File path to load (.txt): ", path)) {
                if (storage.loadFromFile(doc, path)) {
                    editor.clearUndoHistory();
                    std::cout << "Loaded '" << path << "'.\n";
                }
                else {
                    std::cout << "Error: Could not load file from '" << path << "'.\n";
                }
            }
            break;
        }

        case 12: { // Exit
            if (confirmDiscardChanges(doc)) {
                running = false;
                std::cout << "Exiting NrN EDiT.\n";
            }
            break;
        }

        default:
            break;
        }
    }

    return 0;
}
