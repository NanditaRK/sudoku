CC ?= gcc
CFLAGS = -Wall -Wextra -Iinclude

.PHONY: app clean

app: 
	mkdir -p build
	$(CC) $(CFLAGS) src/main.c src/game.c src/board.c src/solver.c -o build/sudoku

test: build/sudoku
	mkdir -p build
	$(CC) $(CFLAGS) tests/test_solver.c tests/test_game.c tests/test_runner.c src/game.c src/board.c src/solver.c -o build/test
clean:
	rm -rf build/*

