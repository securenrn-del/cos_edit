#include "Document.h"
#include "EditorEngine.h"
#include "FileStorage.h"
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>

namespace {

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
            std::string input;
            if (!std::getline(std::cin, input)) {
                return maxVal;
            }

            try {
                size_t processed = 0;
                int value = std::stoi(input, &processed);

                // Reject trailing junk characters like "12abc" or spaces after numbers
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
            std::string input;
            if (!readLineSafe(prompt, input)) {
                return false;
            }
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

            int pos = readInt("Insert at line (1-" + std::to_string(maxPos) + "): ", 1, static_cast<int>(