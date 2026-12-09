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

**What I Completed This Week:**
- Implemented an undo history stack in `EditorEngine` (`canUndo`, `undo`, `clearUndoHistory`) so edits can be reverted cleanly without leaking state across new or loaded files.
- Upgraded `searchText` and `replaceAllText` to support both case-sensitive and case-insensitive matching.
- Refactored `main.cpp` input handling with reusable `try/catch` numeric validation (`std::getline` + `std::stoi`), trailing-character rejection, non-empty line prompts, and strict `y/n` confirmation loops.
- Cleaned up oversized media/archive files from local Git history, added `.gitignore` rules for large binaries and build folders, synced `dev` and `main`, and linked Milestone 3 progress to the GitHub Project board.

**Challenges & How I Resolved Them:**
- Hit GitHub's 100 MB file limit (`GH001: pre-receive hook declined`) when pushing `dev` due to a 162 MB video and zip archive committed earlier in `docs/`. Resolved it by scrubbing both blobs from commit history with `git filter-branch`, running garbage collection (`git gc --prune=now`), updating `.gitignore`, and verifying all prior Week 1–3 commits remained intact.

**Next Steps (Week 4):**
- Complete final end-to-end edge-case testing across all 12 menu operations and file I/O paths.
- Finalize Milestone 4 polish, documentation, and presentation deliverables.