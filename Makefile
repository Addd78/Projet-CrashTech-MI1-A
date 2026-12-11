CC      = gcc
CFLAGS  = -std=c11 -Wall -Wextra -Wpedantic -O2
SRC     = main.c crash_data.c csv_loader.c avl.c crash.c util.c age_data.c year_data.c
OBJ     = $(SRC:.c=.o)

# Ce qui change selon le systeme
# Sous Windows (MinGW) : fichiers en .exe et commandes de cmd
ifeq ($(OS),Windows_NT)
    SHELL  := cmd.exe
    EXE    = .exe
    RM     = del /Q
else
    # Sous Linux / macOS
    EXE    =
    RM     = rm -f
endif

TARGET  = crashTech$(EXE)

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Sous Windows : "make crashTech" marche aussi (sans le .exe)
ifeq ($(OS),Windows_NT)
crashTech: $(TARGET)
.PHONY: crashTech
endif

clean:
	-$(RM) $(OBJ) $(TARGET)

.PHONY: all clean

avl.o: avl.c avl.h crash.h
crash.o: crash.c crash.h util.h
csv_loader.o: csv_loader.c csv_loader.h avl.h crash.h util.h
crash_data.o: crash_data.c crash_data.h avl.h csv_loader.h crash.h
age_data.o: age_data.c age_data.h
year_data.o: year_data.c year_data.h
main.o: main.c crash_data.h year_data.h age_data.h
util.o: util.c util.h
