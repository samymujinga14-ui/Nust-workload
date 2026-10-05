@echo off
setlocal
cd /d "%~dp0"
set "CFLAGS=-std=c11 -Wall -Wextra -Wpedantic -O2"

for %%S in (main.c records.c utilities.c employees.c suppliers.c assets.c budget.c reports.c storage.c) do (
    gcc %CFLAGS% -c %%S
    if errorlevel 1 exit /b 1
)

gcc %CFLAGS% -o mfms.exe main.o records.o utilities.o employees.o suppliers.o assets.o budget.o reports.o storage.o
if errorlevel 1 exit /b 1

echo Build complete: mfms.exe