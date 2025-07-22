# Introduction

This application is a sudoku solver which was created as an exercise to learn
more about application performance. It takes a csv of sudoku boards and their
solution, and then solved them using normal methods (no brute forcing or
backtracking).

At the end I was able to solve the 9 million sudoku set available on kaggle
in under 1 minute, except for two that have to involve guessing (?).

https://www.kaggle.com/datasets/rohanrao/sudoku

# Installation

## Dependencies

### Cmake

```
sudo apt install cmake
```
### WxWidgets

```
sudo apt install wx-common wx3.2-headers libwxgtk3.2-dev
```

# Running

Run the application by feeding it a csv file with sudoku boards.

The format is values row-wise, where 0 is no value. After the board
the solution should be fed too, to check for correct solution.

```
000105007009000803000030200085062004100000000092007000807020509056004020000050006,234185967519276843678439251785962314163548792492317685847621539356794128921853476
```

```
./sudokusolver_cli ../data/sudoku_9mil.csv
```