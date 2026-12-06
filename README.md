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

MILESTONE 1: 

# Console Word Processor

A menu-driven, multi-file C++17 console line and document editor built with native Win32 Console APIs and zero external GUI frameworks.

## Milestone 1 Stand-Up

### 🔎 Overview
This past week I locked in the design and wrapped up Milestone 1 for my C++ Console Word Processor. I got the Visual Studio project and GitHub repo set up with milestone branches and issues, and built out the core multi-file baseline (`Document`, `EditorEngine`, `FileStorage`, and `main.cpp`). Right now it handles viewing, appending, editing, deleting, renaming, input validation, and saving/loading `.txt` files through a clean console menu.

### 🧟 Challenges
Honestly, the biggest hurdle at the start was scoping it right—I originally thought about doing a much heavier 3D console RPG, which would have been way too much for a four-week class timeline. Pivoting to a console word processor with a custom Win32 TUI and mouse support kept it realistic while still giving me something fun to build. To make sure I don't break anything when I add the custom UI later, I kept the `Document` data and `EditorEngine` logic completely separate from the display code so Milestone 1 compiles and runs cleanly on standard `std::cout` first.

### 🏆 Accomplishments
Getting the project structured cleanly across separate `.h` and `.cpp` files with `Document*` pointers, `const` references, and proper `std::cin` validation was a solid win. I also wired up dirty-state tracking (`modified_`) right out of the gate so the app warns you before loading over or exiting with unsaved changes, and got my GitHub milestone workflow running smoothly.

### 🔮 Next Steps
For Milestone 2, I'm going to build the `ConsoleUI` class using a `CHAR_INFO` back-buffer with `WriteConsoleOutputA` so the screen updates without flickering. I'll be setting up the top menu bar, bordered document viewport, and bottom status bar, plus adding line insertion (`insertTextAt()`), character counts, a New Document reset, and arrow-key line selection before I tackle mouse clicks in Milestone 3.


## Week 1 Stand-Up

* **Overview:** Building a modular C++ console word processor (`NrN EDiT` / `cos_edit`) that separates document storage (`Document`), editing logic (`EditorEngine`), file I/O (`FileStorage`), and menu execution (`main.cpp`).
* **Accomplishments:** Created the multi-class `.h`/`.cpp` architecture inside `dev/`, implemented line-based document storage and plain-text `.txt` save/load handlers, and configured the initial text-based menu loop.
* **Challenges:** Keeping strict separation of concerns between user input handling and document state, and keeping the interface strictly standard text-based console output rather than low-level Win32 screen buffers.
* **Next Steps:** Expose `Document` line insertion and add basic search and replace through the console menu with `try/catch` input validation, then merge `dev` into `main` via Pull Request.

## Week 2 Stand-Up

* **Overview:** Expanded the text-based C++ console word processor (`NrN EDiT` / `cos_edit`) inside `dev/` with line insertion, search and replace, character/word statistics, and exception-safe menu input validation.
* **Accomplishments:** Moved the Visual Studio solution and project files into `dev/`, exposed `Document` line insertion in the menu, implemented substring search and global text replacement in `EditorEngine`, added `try/catch` (`std::stoi`) input validation in `main.cpp`, and added line/word/character document statistics.
* **Challenges:** Pivoting away from a low-level Win32 `CHAR_INFO` screen-buffer TUI to keep the application strictly a standard text-based C++ console program, and ensuring off-by-one bounds checks on 1-based menu line numbers vs. 0-based `std::vector` indices.
* **Next Steps:** Implement an in-memory undo snapshot stack for destructive edits and refine search/replace options in Week 3, then harden `.txt` file persistence and overwrite confirmations in Week 4.