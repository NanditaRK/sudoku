CC ?= gcc
CFLAGS = -Wall -Wextra

.PHONY: app all clean

app: 
	$(CC) $(CFLAGS) -Iinclude src/main.c src/game.c src/board.c -o build/sudoku

clean:
	rm -rf ./build/*

