CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -O2
OBJECTS = main.o records.o utilities.o employees.o suppliers.o assets.o budget.o reports.o storage.o

.PHONY: all clean

all: mfms

mfms: $(OBJECTS)
	$(CC) $(CFLAGS) -o $@ $(OBJECTS)

main.o: main.c assets.h budget.h employees.h reports.h storage.h suppliers.h utilities.h
	$(CC) $(CFLAGS) -c main.c

records.o: records.c records.h
	$(CC) $(CFLAGS) -c records.c

utilities.o: utilities.c utilities.h
	$(CC) $(CFLAGS) -c utilities.c

employees.o: employees.c employees.h records.h utilities.h
	$(CC) $(CFLAGS) -c employees.c

suppliers.o: suppliers.c suppliers.h records.h utilities.h
	$(CC) $(CFLAGS) -c suppliers.c

assets.o: assets.c assets.h records.h utilities.h
	$(CC) $(CFLAGS) -c assets.c

budget.o: budget.c budget.h records.h utilities.h
	$(CC) $(CFLAGS) -c budget.c

reports.o: reports.c reports.h records.h
	$(CC) $(CFLAGS) -c reports.c

storage.o: storage.c storage.h records.h
	$(CC) $(CFLAGS) -c storage.c

clean:
	rm -f $(OBJECTS) mfms mfms.exe
