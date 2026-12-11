.RECIPEPREFIX := >

CC ?= cc
CFLAGS ?= -std=c11 -Wall -Wextra
CPPFLAGS ?= -Isrc
LDLIBS ?= -lncurses

SRC = src/main.c src/calendar.c src/notes.c src/ui.c
OBJ = $(SRC:.c=.o)

.PHONY: all run clean
all: cenja

cenja: $(OBJ)
>$(CC) $(LDFLAGS) -o $@ $(OBJ) $(LDLIBS)

run: cenja
>./cenja

clean:
>rm -f $(OBJ) cenja
