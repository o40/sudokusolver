# C port of the solver

I wanted to try to port the sudoku solver to C using Clause Sonnet 3.5 and it was fairly straight forward to do method by method. This C port does not include the GUI since I was more interested in performance and the actual process of porting something using AI.

There were a few minor hick-ups but over all the work flow felt nice.

This version of the solver solves all but two from the 9000000 sudoku set available on kaggle. The remaining two seem to require guessing as a method which is not really something that I want to implement.

https://www.kaggle.com/datasets/rohanrao/sudoku

The C port was a lot faster than the original application, and this is before I did any kind of optimization of the code.

```
time ./solver ../data/sudoku_9mil.csv
Correct: 8999998
Incorrect: 2
Percentage: 100.00%
./solver ../data/sudoku_9mil.csv  255.48s user 1.37s system 2269% cpu 11.318 total
```

## Build

```
mkdir build
cmake -DCMAKE_BUILD_TYPE=Release ..
make -j12
```

## Run

```
export OMP_NUM_THREADS=24
./solver ../data/sudoku_9mil.csv
```