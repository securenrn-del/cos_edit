GitHub Repository Link: https://github.com/securenrn-del/cos_edit

🏷️ Project Title:
Console Word Processor

💡 Project Idea:
Console Word Processor (`NrN EDiT` / `cos_edit`) is a menu-driven, multi-file C++ console line and document editor that runs as a standard text-based console application with zero external GUI libraries or Win32 screen-buffer GUIs. Users can create, view, append, insert, edit, delete, search/replace, and save or load plain-text (*.txt) documents through text-based console prompts.

⚙️ Core Features:

* **Line-by-Line Document Editing:** Create, view with 1-based line numbers, append, insert, edit, and delete lines of text with line, word, and character count statistics.
* **Search & Replace:** Search for matching lines across the active document and replace occurrences with exception-safe `try/catch` menu input validation.
* **Plain-Text File Persistence & Dirty-State Protection:** Save and load `*.txt` documents via `<fstream>` with error handling for missing/unreadable files and unsaved-changes confirmation prompts before overwriting, resetting, or exiting.

🧱 Class Plan:

* **Document (`Document.h` / `Document.cpp`)** — Stores the document's title, ordered lines (`std::vector<std::string>`), and unsaved-changes (`modified_`) flag, exposing safe line mutation methods.
* **EditorEngine (`EditorEngine.h` / `EditorEngine.cpp`)** — Manages a non-owning `Document*` pointer to execute editing actions, line insertion, search/replace, and line, word, and character counts.
* **FileStorage (`FileStorage.h` / `FileStorage.cpp`)** — Handles saving and loading plain-text (`*.txt`) files via `std::ofstream` and `std::ifstream` without coupling file I/O into the data model.
* **`main.cpp`** — Drives the text-based console menu loop with `try/catch` (`std::stoi`) input validation and dirty-state prompts.

🎯 Current Focus:
Week 2 focus is on solidifying the decoupled multi-file console architecture (`Document`, `EditorEngine`, `FileStorage`, and `main.cpp`) with line insertion, search/replace, word/character counts, new-document reset, and `try/catch` input validation while keeping the interface strictly text-based.

## Week 1 Stand-Up

* **Overview:** Building a modular C++ console word processor (`NrN EDiT` / `cos_edit`) that separates document storage (`Document`), editing logic (`EditorEngine`), file I/O (`FileStorage`), and menu execution (`main.cpp`).
* **Accomplishments:** Created the multi-class `.h`/`.cpp` architecture inside `dev/`, implemented line-based document storage and plain-text `.txt` save/load handlers, and configured the initial text-based menu loop.
* **Challenges:** Keeping strict separation of concerns between user input handling and document state, and keeping the interface strictly standard text-based console output rather than low-level Win32 screen buffers.
* **Next Steps:** Expose `Document` line insertion and add basic search and replace through the console menu with `try/catch` input validation, then merge `dev` into `main` via Pull Request.

## Week 2 Stand-Up

* **Overview:** Expanded the text-based C++ console word processor (`NrN EDiT` / `cos_edit`) inside `dev/` with line insertion, search and replace, character/word statistics, new-document reset, and exception-safe menu input validation.
* **Accomplishments:** Moved the Visual Studio solution and project files into `dev/`, exposed `Document` line insertion in the menu, implemented substring search and global text replacement in `EditorEngine`, added `try/catch` (`std::stoi`) input validation in `main.cpp`, added line/word/character counts, and added a New Document option.
* **Challenges:** Pivoting away from a low-level Win32 `CHAR_INFO` screen-buffer TUI to keep the application strictly a standard text-based C++ console program, and ensuring off-by-one bounds checks on 1-based menu line numbers vs. 0-based `std::vector` indices.
* **Next Steps:** Implement an in-memory undo snapshot stack for destructive edits and refine search/replace options in Week 3, then harden `.txt` file persistence and overwrite confirmations in Week 4.

## Week 3 End-of-Week Stand-Up

### 1. Overview
This week I worked on Milestone 3 for **NrN EDiT** in `dev`, focusing on undo support, case-sensitive and case-insensitive search/replace, Day 5 `try/catch` input validation with processed-character tracking, code cleanup, and cleaning oversized files out of Git history.

### 2. Improvements
- Added undo history support (`canUndo`, `undo`, `clearUndoHistory`) in `EditorEngine` and wired option `7` in `main.cpp`.
- Updated search and replace flows to support case-sensitive and case-insensitive matching (`y/n` prompts).
- Refactored input handling in `main.cpp` into focused helpers (`readLineSafe`, `readNonEmptyLine`, `readInt`, `readYesNo`, and `confirmDiscardChanges`) and added `.gitignore` rules for large binaries and build folders.

### 3. Challenges
- Pushing `dev` initially failed on GitHub's 100 MB file limit because earlier commits in `docs/` contained 162 MB `.zip` and `.mp4` files, and PowerShell quote escaping tripped up `git filter-branch`.
- I resolved it by running `git filter-branch` cleanly via `sh.exe` stdin, pruning old backup refs and running garbage collection (`git gc --prune=now --aggressive`), verifying prior commits remained intact, and force-pushing the cleaned history.

### 4. Accomplishments
- Implemented reusable `try/catch` integer validation using `std::getline`, `std::stoi(input, &processed)`, and `processed != input.size()` to reject partial or malformed entries like `2abc` or `3.5` without infinite loops.
- Kept the commit history across `main` and `dev` intact while removing the large binary blobs.

### 5. Next Steps
- Complete remaining edge-case input testing, finish the "Survive the Merge" conflict exercise, and open/link/merge the final `dev` → `main` Pull Request on the GitHub Project board.
- Prepare for Week 4 final polish, testing, and submission requirements.