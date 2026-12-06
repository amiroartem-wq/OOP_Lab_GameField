@echo off
setlocal
chcp 65001 > nul
for %%P in ("x64\Debug" "x64\Release" "Debug" "Release") do (
    if exist "%~dp0%%~P\OOP_Lab_GameField.exe" (
        "%~dp0%%~P\OOP_Lab_GameField.exe" %*
        goto :finished
    )
)
echo Build the solution in Visual Studio first.
exit /b 1

:finished
exit /b %errorlevel%
