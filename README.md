# Sudoku

A fun side project to create sudoku in C. Work in progress.

## Creating a sudoku board solver
I looked into different ways to generate the sudoku board as a fully solved board and came across this paper: https://arxiv.org/pdf/2507.09708

It showed that pure backtracking performed worse (in terms of average solving time) than generating a solved board based on how humans would do it paired with some neat tricks and backtracking for the remaining squares.

I plan on implementing the backtracking approach as the solving time difference shouldn't be too significant for 9x9 grid.

## Generating a board that varies in difficulty

Once we have a solved board, the best way to introduce difference in difficulty is by the number of squares that are removed.

Although this isn't a guaranteed way to measure difficulty, it is often true. 

The only caveat is when removing numbers from the solved puzzle that is generated in solver.c, we have to ensure we still only
have one possible solution for the sudoku.


## Future things to do

There are some things that I want to do in the future with the sudoku board: 

~~ - create a sudoku board square data structure ~~
~~    - this will help keep track of wether the square is a given square (generated at the start) or filled in by user ~~
~~ - add graphics wether it be a better tui with color or highligting of the user chosen square or a gui ~~
~~ - incorporate timing and playing multiple games that show stats ~~
- add color graphics with something like notcurses or some other c graphics library
