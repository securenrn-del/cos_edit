# Milestone 3: Refactoring, Refinement & Input Validation — NrN EDiT

## 1. Overview
During Week 3, development on **NrN EDiT** moved from basic feature wiring to structural cleanup, undo support, case-aware text operations, and Day 5 processed-character `try/catch` input validation inside `/dev`.

## 2. Features Added & Expanded
- **Undo History Stack (`EditorEngine`):** Added snapshot tracking (`canUndo()`, `undo()`, and `clearUndoHistory()`) so users can revert recent document edits without carrying stale undo states across new or loaded files.
- **Case-Sensitive & Case-Insensitive Search/Replace:** Updated `searchText` and `replaceAllText` workflows in `main.cpp` to prompt for case sensitivity (`y/n`) before executing matches.
- **Unsaved-Changes & Empty-Document Guards:** Added `confirmDiscardChanges` checks before discarding a document, loading a file, or exiting, and blocked edit/search/replace operations when the document has zero lines.

## 3. Refactoring & System Design Changes
- **Decoupled Input Helpers in `main.cpp`:** Extracted `readLineSafe`, `readNonEmptyLine`, `readInt`, `readYesNo`, and `confirmDiscardChanges` into an anonymous namespace so `main()` focuses on menu routing and `Document` / `EditorEngine` / `FileStorage` coordination.
- **Safe Integer Width Checks:** Guarded `size_t` line counts against `std::numeric_limits<int>::max()` before narrowing to `int` for `readInt`.
- **Repository & Ignore Hygiene:** Removed oversized `.zip` and `.mp4` files from `docs/` in Git history and added `.gitignore` rules for large media, archives, and build output folders (`x64/`, `x86/`, `Debug/`, `Release/`).

## 4. Input Validation Improvements (Day 5 Approach)
- **Processed-Character Tracking with `try/catch`:** Replaced legacy stream-clearing patterns with `std::getline` + `std::stoi(input, &processed)` wrapped in `try/catch` (`std::invalid_argument` and `std::out_of_range`).
- **Rejecting Partially Valid & Malformed Inputs:** Checked `processed != input.size()` so inputs like `2abc`, `3.5`, trailing spaces/symbols, or out-of-range integers are rejected cleanly and re-prompted without infinite loops or crashes.
- **Strict `y/n` and Non-Empty Prompts:** Enforced `y/yes/n/no` loops in `readYesNo` and non-empty checks in `readNonEmptyLine` for search queries, rename titles, and file paths.

## 5. Why These Changes Were Made
- Catching only the leading digits of an input causes silent bugs or unexpected parsing behavior; verifying `processed == input.size()` and catching `std::stoi` exceptions keeps console input predictable.
- Isolating undo state on new/loaded documents prevents accidental cross-file undos, and keeping large binary artifacts out of Git history keeps `dev` and `main` clean and pushable.