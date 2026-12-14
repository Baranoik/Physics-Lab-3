@echo off
cd /d "%~dp0"
g++ -std=c++14 -O2 main.cpp physics.cpp console_body.cpp -o lab.exe
if errorlevel 1 goto end
lab.exe
:end
pause
