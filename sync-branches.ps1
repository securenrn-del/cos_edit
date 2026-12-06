param(
    [string]$CommitMessage = "Update Milestone 2 docs and comments"
)

Set-StrictMode -Version Latest
$ErrorActionPreference = "Stop"

git checkout dev

$status = git status --porcelain
if ($status) {
    git add .
    git commit -m $CommitMessage
}

git push origin dev

git checkout main
git pull origin main
git merge --no-edit dev
git push origin main

git checkout dev
Write-Host "Done: dev pushed, merged into main, pushed to origin/main, and switched back to dev." -ForegroundColor Green
