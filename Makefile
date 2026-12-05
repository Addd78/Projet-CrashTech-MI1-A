CC      = gcc
CFLAGS  = -std=c11 -Wall -Wextra -Wpedantic -O2
SRC     = main.c crash_data.c csv_loader.c avl.c crash.c util.c
OBJ     = $(SRC:.c=.o)
LIBOBJ  = $(filter-out main.o,$(OBJ))

# Windows (MinGW) : programmes en .exe et commandes de cmd
ifeq ($(OS),Windows_NT)
    SHELL  := cmd.exe
    EXE    = .exe
    RM     = del /Q
    CHECK  = for %f in ("Data (small)\*.csv") do @(check_tree.exe "%~f" || exit 1)
else
    EXE    =
    RM     = rm -f
    CHECK  = for f in "Data (small)"/*.csv; do ./check_tree "$$f" || exit 1; done
endif

TARGET  = crashTech$(EXE)
TEST    = check_tree$(EXE)

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Test de cohérence de l'AVL sur les petits jeux de données
$(TEST): tests/check_tree.c $(LIBOBJ)
	$(CC) $(CFLAGS) -o $@ $^

ifeq ($(OS),Windows_NT)
crashTech: $(TARGET)
check_tree: $(TEST)
.PHONY: crashTech check_tree
endif

check: $(TEST)
	@$(CHECK)

clean:
	-$(RM) $(OBJ) $(TARGET) $(TEST)

.PHONY: all clean check

avl.o: avl.c avl.h crash.h
crash.o: crash.c crash.h util.h
csv_loader.o: csv_loader.c csv_loader.h avl.h crash.h util.h
crash_data.o: crash_data.c crash_data.h avl.h csv_loader.h crash.h
main.o: main.c crash_data.h
util.o: util.c util.h
