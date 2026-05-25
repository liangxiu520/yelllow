@echo off
cd /d "c:\Users\HUAWEI\Documents\trea\big"
echo === Git Log === > git_output.txt
git log --oneline >> git_output.txt
echo. >> git_output.txt
echo === Git Branch === >> git_output.txt
git branch >> git_output.txt
echo. >> git_output.txt
echo === Git Remote === >> git_output.txt
git remote -v >> git_output.txt
echo. >> git_output.txt
echo === Git Status === >> git_output.txt
git status >> git_output.txt
echo Done!
type git_output.txt