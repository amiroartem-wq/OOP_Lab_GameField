@echo off
chcp 1251 > nul

if exist "x64\Debug\OOP_Lab_GameField.exe" (
    "x64\Debug\OOP_Lab_GameField.exe"
) else if exist "..\x64\Debug\OOP_Lab_GameField.exe" (
    "..\x64\Debug\OOP_Lab_GameField.exe"
) else (
    echo [ОШИБКА] Файл OOP_Lab_GameField.exe не найден!
)

echo.
pause