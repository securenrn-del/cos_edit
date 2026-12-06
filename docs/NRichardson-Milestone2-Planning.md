> Use this worksheet to plan the next phase of your project \*\*before you begin coding\*\*

> Be clear, specific, and intentional—this will guide your development this week.

\---

📌 Project Overview

Project Name:

→ Console Word Processor (`NrN EDiT` / `cos\_edit`)



What does your program currently do? (1–3 sentences)  

→ It is a text-based C++ console word processor structured across `Document`, `EditorEngine`, `FileStorage`, and `main.cpp` inside `/dev`. Users can create or rename a document, view lines with word and character counts, append or insert lines, edit or delete lines, search and replace text, save/load `.txt` files with unsaved-change prompts, and enter numeric choices using `try/catch` (`std::stoi`) validation.

\---

🔍 Current Progress Check

What is working right now?  

→ Line storage and mutation (`Document`), viewing with line/word/character counts, appending, inserting at a 1-based line, editing/deleting lines, case-sensitive search and global replace (`EditorEngine`), plain-text `.txt` save/load (`FileStorage`), dirty-state (`modified\_`) prompts, and `try/catch` (`std::stoi`) menu input validation (`main.cpp`).



What is NOT working or incomplete?  

→ An in-memory undo snapshot stack for reverting edits is not yet implemented, search/replace only supports exact substring matching and replace-all rather than case-insensitive or single-occurrence options, and `FileStorage` does not yet prompt before overwriting an existing file or auto-append `.txt` when omitted.



What feels confusing or messy in your code?  

→ Keeping 1-based user line numbers in the menu and `EditorEngine` aligned with 0-based `std::vector` indices in `Document`, plus making sure `modified\_` is reset cleanly after operations like New Document or file load/save without leaving stale flags.

\---

🚀 Feature Planning

List the features you plan to add or improve this week.

Feature 1

Name:  

→ Undo Snapshot History Stack



What does this feature do?  

→ Saves snapshots of document line states before destructive or mutating edits (such as appending, inserting, editing, deleting lines, or replacing text) so the user can undo their last change from the console menu.



Why is this feature important?  

→ Accidental line edits, deletions, or broad text replacements are easy to make in a console editor, and an undo stack lets users recover mistakes safely without losing the rest of their document.

\---

Feature 2

Name:  

→ Refined Search \& Replace Options



What does this feature do?  

→ Expands search and replace in `EditorEngine` and `main.cpp` to support case-insensitive matching alongside case-sensitive search, plus clear reporting of matched lines and replacement counts.



Why is this feature important?  

→ Real text editing often involves mixed casing across lines, and clear match/replacement feedback makes finding and updating text much more reliable.

\---

Feature 3 (optional)

Name:  

→ Safer File Persistence \& Overwrite Checks



What does this feature do?  

→ Improves `FileStorage` and `main.cpp` file prompts by warning before overwriting an existing file on disk and handling missing or empty filenames cleanly.



Why is this feature important?  

→ Prevents accidental clobbering of existing `.txt` files when saving and keeps file I/O errors predictable and clear to the user.

\---

🧩 System Design Updates

Will you need to create any new classes? If so, which ones?  

→ No new classes are needed right now; the existing `Document`, `EditorEngine`, `FileStorage`, and `main.cpp` structure covers the upcoming features cleanly.



Will you modify any existing classes? How?  

→ `EditorEngine` (`EditorEngine.h` / `EditorEngine.cpp`) will maintain an undo history stack of document line snapshots and add refined search/replace helpers; `Document` (`Document.h` / `Document.cpp`) will stay focused on line storage, indexing, and dirty-state tracking; `FileStorage` and `main.cpp` will refine file prompts and menu options.



What data structures will you use (vectors, 2D vectors, etc.)?  

→ `std::vector<std::string>` for document lines, `std::vector<std::vector<std::string>>` (used as a stack via `push\_back` / `pop\_back` / `back`) for undo line snapshots, and `std::string` for titles, lines, search queries, and filenames.

\---

🔄 Program Flow

Describe how a user interacts with your program:

Program starts → Initializes a `Document` (`Draft\_01`), `EditorEngine`, and `FileStorage` in `main.cpp` and enters the text-based console menu loop.



User chooses → Selects a numbered menu option using `readInt`, which reads a line with `std::getline` and validates it with `std::stoi` inside `try/catch` blocks.



Program responds → Executes the requested `EditorEngine` or `FileStorage` action, checks bounds or unsaved-change confirmations when needed, updates `modified\_` state, and prints status or document output.



Loop/next step → Returns to the main console menu until the user selects Exit (after confirming any unsaved changes).

\---

🎯 Usability Improvements

How will you make your program easier to use this week?

Clearer prompts:  

→ Show valid 1-based line ranges clearly before prompting for line numbers, clarify empty-document/empty-query cases up front, and report exact match and replacement counts.



Better error handling:  

→ Keep all numeric prompts on `std::getline` + `std::stoi` inside `try/catch` (`std::invalid\_argument` and `std::out\_of\_range`) with clear retry messages and zero infinite loops on letters, symbols, negatives, or out-of-range numbers.



Improved menu/navigation:  

→ Group editing, search/replace, undo, and file actions cleanly in the numbered text menu and guard destructive actions (`New Document`, `Load from File`, `Exit`) with `confirmDiscardChanges`.

\---

⚠️ Potential Challenges

What do you think will be the hardest part this week?  

→ Pushing snapshots at the right moment before edits without recording no-op or failed edits, and keeping `modified\_` accurate when undoing back to a saved or clean state.



What is your plan if you get stuck?  

→ Trace the state changes step by step on a small test document in Visual Studio, test edge cases (empty document, single line, invalid menu inputs), review lecture notes/examples, and ask for help on Discord if needed.

\---

📈 Level Up Goal

What skill are you focusing on improving this week?  

→ Understanding, explaining, and taking ownership of my C++ code—specifically state management, bounds checking, and exception-safe input handling.



What will you do to improve it?  

(e.g., tutorial, practice, debugging, office hours)  

→ Step through each function in Visual Studio, test tricky/invalid console inputs manually, review the Day 3 `try/catch` validation pattern, and explain how each class works during my progress video.

\---

🗓️ Task Breakdown (GitHub Issues Planning)

List the tasks you plan to create as GitHub Issues:

\[ ] Implement undo snapshot stack in EditorEngine and add Undo menu action

\[ ] Add case-insensitive search option and clearer search/replace feedback

\[ ] Add overwrite confirmation prompt before saving over an existing file

\[ ] Test invalid, negative, non-numeric, and out-of-range inputs across all menus

\---

🔥 Final Check

Before you start coding, ask yourself:

\[x] Do I know what I’m building this week?  

\[x] Do I know where to start?  

\[x] Did I break my work into small tasks?  

If yes → start coding 🚀  

If no → refine your plan first  

\---

😈 Final Thought

> Plan it now… or debug it later.

