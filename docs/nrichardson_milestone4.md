# Milestone 4: Final Polish, Hardening & Release — NrN EDiT

## 1. Overview
In the final milestone, **NrN EDiT** moved from feature-complete development to a hardened, polished, and verified C++ console word processor inside `/dev`. This week focused on closing out remaining reliability issues in file persistence, input parsing, integer narrowing safety, and text replacement performance, followed by end-to-end regression testing.

## 2. Final Features & Hardening Added
- **Atomic File Loading with Stream Verification (`FileStorage.cpp`):**
  - Updated `loadFromFile()` to read lines into a temporary `std::vector<std::string>` buffer before clearing the active `Document`. If an I/O error (`in.bad()`) occurs during reading, the user's current document remains intact.
  - Updated `saveToFile()` to reject empty filenames, verify stream state after every line write (`if (!out) return false;`), and explicitly call `out.flush()` before checking `out.good()`.
- **Modified-Flag Reset on Save (`main.cpp`):**
  - Cleared the document's dirty flag (`doc.setModified(false)`) immediately after a successful `storage.saveToFile()` call in menu option `10`, removing the `*` indicator and preventing false unsaved-changes warnings on exit.
- **Full `size_t` to `int` Overflow Guards (`main.cpp`):**
  - Extended the `std::numeric_limits<int>::max()` bounds check from `case 2` (Insert Line) to `case 3` (Edit Line) and `case 4` (Delete Line) before casting `doc.lineCount()` to `int` for `readInt()`.

## 3. Refactoring Improvements
- **In-Place Search Buffer Updates in `EditorEngine::replaceAllText()`:**
  - Precomputed `foldedReplacement` once outside the line loop and updated `searchLine` in place using `replace()` instead of calling `toLowerCopy(line)` again on every match occurrence within the same line.
- **Whitespace Trimming Helper (`main.cpp`):**
  - Extracted `trimWhitespace()` into the anonymous namespace so both `readInt()` and `readYesNo()` share consistent leading/trailing whitespace handling without duplicating logic.
- **Clean Separation of Concerns Maintained:**
  - Kept data storage (`Document`), editing/undo/statistics logic (`EditorEngine`), plain-text persistence (`FileStorage`), and console I/O routing (`main.cpp`) cleanly isolated with non-owning pointer usage (`Document* activeDoc_`) and const-reference returns.

## 4. Bug Fixes
- **Fixed Stale Unsaved-Changes Prompt After Save (Issue #18):** Previously, saving a document did not clear `modified_`, causing `confirmDiscardChanges()` to warn the user even when exiting immediately after a save.
- **Fixed Active Document Wipe on Failed Load (Issue #18):** Previously, `loadFromFile()` cleared the target document before verifying that all reads completed without error.
- **Fixed Potential `size_t` Narrowing in Edit/Delete Menus (Issue #17):** Added missing upper-bound checks prior to casting `doc.lineCount()` to `int` in `case 3` and `case 4`.
- **Fixed Whitespace-Padded Input Rejection (Issue #16):** Inputs such as `" 1 "` or `" y "` are now trimmed before validation instead of being rejected as invalid.

## 5. Usability Updates
- Clearer handling of whitespace-padded menu numbers and `y/n` confirmation prompts (including empty-after-trim rejection in `readInt()`).
- Consistent dynamic menu status showing `(unavailable)` next to `7. Undo Last Edit` when no undo snapshot exists.
- Empty-document guards across Edit, Delete, Search, and Replace menus, plus CRLF (`\r`) stripping on load for cross-platform `.txt` compatibility.

## 6. Final Testing Checklist
The following areas were verified after the final changes:
- **Core editing:** Append, Insert (top/middle/end), Edit, Delete, and Undo across all mutating operations.
- **Search & Replace:** Case-sensitive and case-insensitive matches, replacements where the replacement string contains the target substring, and single-snapshot undo of multi-line replacements.
- **File I/O:** Saving clears `*`, exiting right after save does not trigger `confirmDiscardChanges()`, loading a nonexistent or unreadable file preserves the active document, and CRLF `.txt` files load cleanly.
- **Invalid Input:** Blank Enter, whitespace-only input, `2abc`, `3.5`, out-of-range integers, negative numbers, and EOF behavior.
- **Navigation & Exit:** New Document, Rename Document, Load Document, and Exit all prompt correctly when unsaved changes exist and exit cleanly when confirmed.
