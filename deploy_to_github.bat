@echo off
setlocal

cd /d "c:\Users\HUAWEI\Documents\trea\big"

echo === 初始化 Git 仓库 ===
rmdir /s /q .git
git init

echo === 配置 Git 用户信息 ===
git config user.name "liangxiu520"
git config user.email "your-email@example.com"

echo === 添加所有文件 ===
git add .

echo === 提交更改 ===
git commit -m "Initial commit: FTXUI Calculator with CMake"

echo === 设置分支名称 ===
git branch -M main

echo === 添加远程仓库 ===
git remote add origin https://github.com/liangxiu520/yelllow.git

echo === 推送到 GitHub ===
git push -u origin main

echo.
echo === 完成! ===
echo 请检查上面的输出，看是否有错误信息。
pause