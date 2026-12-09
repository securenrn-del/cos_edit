## Week 3 Milestone 3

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