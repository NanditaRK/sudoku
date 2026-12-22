# Sudoku

A fun side project to create sudoku in C. Work in progress.

## Game board generation
I looked into different ways to generate the sudoku board and came across this paper: https://arxiv.org/pdf/2507.09708

It showed that pure backtracking performed worse (in terms of average solving time) than generating a solved board based on how humans would do it paired with some neat tricks and backtracking for the remaining squares.

I plan on implementing the backtracking approach as the solving time difference shouldn't be too significant for 9x9 grid.
