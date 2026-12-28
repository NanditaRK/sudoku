CC ?= gcc
CFLAGS = -Wall -Wextra -std=c11 -D_POSIX_C_SOURCE=199309L -Iinclude

.PHONY: app test clean

app:
	mkdir -p build
	$(CC) $(CFLAGS) src/main.c src/game.c src/board.c src/solver.c src/timer.c src/stats.c -o build/sudoku

test: build/sudoku
	mkdir -p build
	$(CC) $(CFLAGS) tests/test_solver.c tests/test_game.c tests/test_runner.c src/game.c src/board.c src/solver.c -o build/test

build/sudoku:
	mkdir -p build
	$(CC) $(CFLAGS) src/main.c src/game.c src/board.c src/solver.c src/timer.c src/stats.c -o build/sudoku

clean:
	rm -rf build/*
