# Version Control \& Markdown Documentation

**Course:** COS119-O (Version Control \& Markdown Documentation)  
**Student:** Nathaniel Richardson  
**Date:** November 29, 2026 (Due: November 30, 2026)

This document covers core terminal commands, version control concepts, Git workflows, and `.gitignore` practices as reference material for my C++ development work.

\---

## Topic: Terminal

Professional developers use the terminal every day to navigate filesystems, run build tools, and manage source control quickly without relying solely on graphical menus.

### 1\. Essential Terminal Commands

* `clear` (or `cls` in Windows Command Prompt): Clear the Screen
* `pwd`: Print the "Working Directory" (shows the current folder path)
* `ls`: List files and folders
* `ls -a`: List files and folders, including invisible (dot) files
* `ls -lh`: List all files and folders in human-readable form (showing sizes like KB, MB, GB)
* `cd <folder\_path>`: Change directory
* `cd /`: Change directory, go to root directory
* `cd \~` (or `cd` with no arguments): Change directory and go to user home directory
* `cd ..`: Change directory, go up one folder level
* `cd ../..`: Change directory, go up two folder levels
* `cd \~/Desktop`: Change directory to my desktop!

### 2\. Folder Drop

When I type `cd ` followed by a space, drag a folder from File Explorer or Finder into the terminal window, and press Enter, the operating system automatically pastes the full path to that folder (wrapping it in quotes if the path contains spaces or special characters) and switches the active working directory directly to that folder. That saves typing long paths by hand and prevents path typos.

\---

## Topic: Version Control \& Git

Version control, also known as revision control, tracks changes to files over time so you can inspect history, compare revisions, collaborate safely, and roll back mistakes when needed.

### 1\. Three Types of Version Control

1. **Local Version Control Systems (LVCS):** Stores revision patches/history in a local database on a single machine (for example, RCS). It is simple for solo work on one computer, but makes collaboration across multiple machines or developers difficult and carries single-disk failure risk.
2. **Centralized Version Control Systems (CVCS):** Uses a single central server that holds the full project history while clients check out working copies (for example, Subversion / SVN or Perforce). Team members can share code more easily, but offline work is limited and a central server outage or corruption can disrupt the team.
3. **Distributed Version Control Systems (DVCS):** Every contributor's local machine clones the entire repository, including its full commit history (for example, Git or Mercurial). Developers can commit, branch, diff, and inspect history offline, push/pull changes across remotes, and keep full backups even if a remote server goes down.

### 2\. Essential Git Commands

* `git clone <repository-url>`: Clone a repository onto your local machine
* `git config --global user.name "Your Name"`: Set up a global user name for commit authorship
* `git config --global user.email "your-email@example.com"`: Set up a global email address (to match my GitHub account email)
* `git status`: Shows the current state of your working directory and staging area (modified, untracked, and staged files)
* `git add <file>` (or `git add .`): Add modified/new files to the staging area for the next commit
* `git commit -m "Meaningful commit message"`: Make a commit with a new message recording the staged snapshot
* `git log` (or `git log --oneline --graph`): Show commit history
* `git help` (or `git <command> --help`): Show Git's help screen or documentation for a specific command

### 3\. Connecting to GitHub Using Terminal (HTTPS)

1. Create a new repository on GitHub (without initializing conflicting files if you already have a local repo, or clone the newly created repository URL directly).
2. Copy the repository's **HTTPS** clone URL from GitHub (for example, `https://github.com/<username>/<repo-name>.git`).
3. In Terminal, either run `git clone <https-url>` to download the repo locally, or navigate into an existing local Git repo and run `git remote add origin <https-url>` (and verify with `git remote -v`).
4. When pushing or pulling over HTTPS for the first time, authenticate using GitHub's browser/credential prompt or a Personal Access Token (PAT) stored in your system's Git credential manager.
5. Stage and commit changes locally (`git add .` and `git commit -m "..."`), then push to GitHub using `git push -u origin main` (or your current branch name).

### 4\. Using `.gitignore` and Why It's Important

**Purpose of `.gitignore`:**  
A `.gitignore` file tells Git which untracked files, build outputs, temporary artifacts, and environment/local config files should be excluded from `git status` and never committed to the repository. This keeps commits focused on source code and documentation, avoids merge conflicts on generated files, and prevents accidentally leaking local secrets or machine-specific settings.

**What `.DS\_Store` is and why to ignore it:**  
`.DS\_Store` (Desktop Services Store) is a hidden metadata file automatically created by macOS Finder in folders to store custom view options like icon positions and window layout. Ignoring it keeps repositories clean across platforms and prevents noisy, irrelevant diffs or tracking issues when working on a codebase.

**Other files/folders to add to `.gitignore` and why:**  
In a C++ / Visual Studio project, I would add `.vs/`, `x64/`, `x86/`, `Debug/`, `Release/`, `\*.user`, and `build/` (for CMake/out-of-source builds). Those directories and files contain huge compiled binaries, intermediate object files, and local IDE state that get regenerated on build and bloat the Git history if committed.

\---

## Reference Links

**Research Summary:**  
The most helpful resources this past week were Git's official documentation and Markdown guides because they gave clear, practical explanations of staging vs. committing, ignoring build/OS clutter with `.gitignore`, and formatting technical notes cleanly for GitHub. Having concise command references right alongside workflow explanations made it much easier to connect terminal commands to everyday project habits.

* **Terminal Commands:** [GNU Bash Reference Manual](https://www.gnu.org/software/bash/manual/bash.html) and [Microsoft Learn — Windows Command Line / PowerShell](https://learn.microsoft.com/en-us/windows-server/administration/windows-commands/windows-commands)
* **Three Types of Version Control:** [Git Documentation — Getting Started: About Version Control](https://git-scm.com/book/en/v2/Getting-Started-About-Version-Control)
* **Git Commands:** [Git Documentation — Reference](https://git-scm.com/docs)
* **Connecting to GitHub Using Terminal:** [GitHub Docs — About Remote Repositories](https://docs.github.com/en/get-started/git-basics/about-remote-repositories) and [GitHub Docs — Which Remote URL Should I Use?](https://docs.github.com/en/get-started/getting-started-with-git/about-remote-repositories#which-remote-url-should-i-use)
* **Using `.gitignore` and Why It's Important:** [GitHub Docs — Ignoring Files](https://docs.github.com/en/get-started/getting-started-with-git/ignoring-files) and [Git — gitignore Documentation](https://git-scm.com/docs/gitignore)
* **Markdown \& Course Resources:** [GitHub Docs — Mastering Markdown](https://docs.github.com/en/get-started/writing-on-github/getting-started-with-writing-and-formatting-on-github/basic-writing-and-formatting-syntax) and [GitHub Skills — Mastering Markdown](https://skills.github.com/)

