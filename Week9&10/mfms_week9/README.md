# MFMS Week 9-10

A modular, menu-driven C program for employees, suppliers, assets, and budgets.

## Build

On Windows, run:

```sh
build.bat
```

The batch file compiles each source file independently with `-c` and links the object files into `mfms.exe`. On Unix-like systems with GNU Make installed, run `make`; the Makefile follows the same separate-compile/link flow. Run the application on Windows with `.\\mfms.exe`, or on Unix-like systems with `./mfms`.

To show the individual compile and link commands explicitly:

```sh
gcc -std=c11 -Wall -Wextra -Wpedantic -c main.c
gcc -std=c11 -Wall -Wextra -Wpedantic -c records.c
gcc -std=c11 -Wall -Wextra -Wpedantic -c utilities.c
gcc -std=c11 -Wall -Wextra -Wpedantic -c employees.c
gcc -std=c11 -Wall -Wextra -Wpedantic -c suppliers.c
gcc -std=c11 -Wall -Wextra -Wpedantic -c assets.c
gcc -std=c11 -Wall -Wextra -Wpedantic -c budget.c
gcc -std=c11 -Wall -Wextra -Wpedantic -c reports.c
gcc -std=c11 -Wall -Wextra -Wpedantic -c storage.c
gcc -o mfms main.o records.o utilities.o employees.o suppliers.o assets.o budget.o reports.o storage.o
```

## Persistence

Text files are stored in `data/`: `employees.txt`, `suppliers.txt`, `assets.txt`, and `budgets.txt`. Select **Save data** and **Load data** from the menu. Malformed rows are skipped and reported; a missing file is reported without discarding the current in-memory records. The backup option copies available data files into `data/backup/`.

Employees can also be saved to and loaded from `data/employees.bin`. This is a compact binary snapshot of the local C `Employee` structure, so it is intended for this program/compiler and is not a portable interchange format. Text files are readable and more portable, while binary files are smaller/faster but depend on the structure layout and machine representation.

The line-based text format uses `|` separators. Input replaces `|` and tab characters in fields to preserve valid records.
