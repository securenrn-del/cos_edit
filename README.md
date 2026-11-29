GitHub Repository Link:https://github.com/securenrn-del/cos_edit

🏷️ Project Title:
Console Word Processor

💡 Project Idea:
Console Word Processor is a menu-driven, multi-file C++17 console line and document editor that runs natively inside the Windows Console window with zero external GUI libraries. Users can create, view, append, insert, edit, delete, search/replace, and save or load plain-text (*.txt) documents, transitioning from a standard console menu baseline into a flicker-free native Win32 TUI (WriteConsoleOutputA) with mouse click and scroll-wheel navigation (ReadConsoleInputA).

⚙️ Core Features:

Line-by-Line Document Editing: Create, view with 1-based line numbers, append, insert, edit, and delete lines of text with real-time word and character statistics.

Custom Win32 Console TUI & Mouse Support: Flicker-free CHAR_INFO back-buffer rendering featuring a clickable top menu bar, scrollable document viewport, inline prompt bar, and status bar alongside full keyboard fallback.

Search, Replace & Undo History: Find and replace text across the active document, copy/paste lines, and revert edits using an in-memory snapshot undo stack.

Plain-Text File Persistence & Dirty-State Protection: Save and load *.txt documents via <fstream> with error handling for missing/unreadable files and unsaved-changes confirmation prompts before overwriting or exiting.

🧱 Class Plan:

Document (Document.h / Document.cpp) — Stores the document's title, ordered lines (std::vector<std::string>), and unsaved-changes (modified_) flag, exposing safe line mutation methods.

EditorEngine (EditorEngine.h / EditorEngine.cpp) — Manages a non-owning Document* pointer to execute editing actions, word/character counts, search/replace, line clipboard operations, and the undo snapshot stack.

FileStorage (FileStorage.h / FileStorage.cpp) — Handles saving and loading plain-text (*.txt) files via std::ofstream and std::ifstream without coupling file I/O into the data model.

ConsoleUI (ConsoleUI.h / ConsoleUI.cpp) — Renders the native Win32 Console TUI via a std::vector<CHAR_INFO> back-buffer and processes mouse clicks, scroll-wheel events, and keyboard input.

🎯 Current Focus:
I am focusing first on locking in the decoupled multi-file foundation (Document, EditorEngine, FileStorage, and main.cpp) with full input validation and dirty-state tracking on standard console I/O so the core data and editing logic are solid before layering on the Win32 ConsoleUI TUI in Milestone 2.