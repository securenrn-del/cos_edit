# Milestone 2 Documentation — Console Word Processor (`cos_edit` / `NrN EDiT`)

## Features Added This Week
* **Line Insertion:** Exposed `Document::insertLine` through `EditorEngine::insertAtLine` and added a menu option in `main.cpp` to insert a line at a 1-based position.
* **Search & Replace:** Added `EditorEngine::searchText` to locate matching lines and `EditorEngine::replaceAllText` to replace text across document lines with a replacement count report.
* **Document Statistics:** Added `EditorEngine::countCharacters()` alongside `countWords()` and line count in `EditorEngine::printDocument()`.
* **New Document Reset:** Added a New Document menu option in `main.cpp` with unsaved-changes confirmation (`confirmDiscardChanges`) and clean state reset.

## Changes to Code Structure
* Moved the Visual Studio solution (`NrN EDiT.slnx`) and `ConsoleApplication1` project files (`Document.h/.cpp`, `EditorEngine.h/.cpp`, `FileStorage.h/.cpp`, `main.cpp`) into `/dev` to match the required repository layout.
* Expanded `EditorEngine.h` and `EditorEngine.cpp` with insertion, search, replace, and character-counting methods while keeping `Document` focused on line storage/mutation and `FileStorage` focused on file I/O.
* Updated `readInt` in `main.cpp` to parse input via `std::getline` and `std::stoi` inside `try/catch` blocks (`std::invalid_argument` and `std::out_of_range`) rather than relying on `cin.clear()` and `cin.ignore()`.

## Usability Improvements & Why They Changed
* **Exception-Safe Numeric Prompts:** Replacing stream-recovery loops with `try/catch` around `std::stoi` prevents infinite loops or crashes when a user enters letters, symbols, negative numbers, or out-of-range menu/line numbers.
* **Clearer Bounds & Feedback:** Line-edit, delete, insert, search, and replace prompts check for empty documents or empty search/replace targets up front and print clear status/match counts.
* **Pure Text-Based Console Interface:** Kept interaction strictly text-based (`std::cout` and `std::getline`) rather than introducing a Win32 `CHAR_INFO` back-buffer TUI, aligning with course console requirements and keeping input/output predictable.