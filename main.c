#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <omp.h>
#include "neighbors.h"
#include "method.h"
#include <stdio.h>

typedef struct
{
    long offset;
    size_t length;
} FileOffset;

typedef struct
{
    FileOffset *offsets;
    size_t count;
    size_t capacity;
} OffsetArray;

typedef struct
{
    // uint16_t board[9][9];
    char board[82];
    char solution[82]; // 81 chars + null terminator
} PuzzleData;

OffsetArray *collect_file_offsets(const char *filename)
{
    FILE *fp = fopen(filename, "rb");
    if (!fp)
        return NULL;

    OffsetArray *offsets = malloc(sizeof(OffsetArray));
    offsets->capacity = 10000; // Initial capacity
    offsets->count = 0;
    offsets->offsets = malloc(offsets->capacity * sizeof(FileOffset));

    char buffer[256];
    long offset = 0;

    while (fgets(buffer, sizeof(buffer), fp))
    {
        size_t len = strlen(buffer);
        if (len == 164)
        { // 163 chars + newline
            if (offsets->count >= offsets->capacity)
            {
                offsets->capacity *= 2;
                offsets->offsets = realloc(offsets->offsets,
                                           offsets->capacity * sizeof(FileOffset));
            }
            offsets->offsets[offsets->count].offset = offset;
            offsets->offsets[offsets->count].length = len;
            offsets->count++;
        }
        offset += len;
    }

    fclose(fp);
    return offsets;
}

int main(int argc, char *argv[])
{
    // TODO: Link OMP
    if (argc != 2)
    {
        fprintf(stderr, "Usage: %s <puzzle_file.csv>\n", argv[0]);
        return 1;
    }

    OffsetArray *offsets = collect_file_offsets(argv[1]);
    if (!offsets)
    {
        fprintf(stderr, "Failed to read file\n");
        return 1;
    }

    FILE *fp = fopen(argv[1], "rb");
    if (!fp)
    {
        free(offsets->offsets);
        free(offsets);
        return 1;
    }

    PuzzleData *puzzles = malloc(offsets->count * sizeof(PuzzleData));
    char buffer[256];

    for (size_t i = 0; i < offsets->count; i++)
    {
        fseek(fp, offsets->offsets[i].offset, SEEK_SET);
        size_t bytesRead = fread(buffer, 1, offsets->offsets[i].length, fp);
        buffer[offsets->offsets[i].length] = '\0';

        strncpy(puzzles[i].board, buffer, 81);
        puzzles[i].board[81] = '\0';
        strncpy(puzzles[i].solution, buffer + 82, 81);
        puzzles[i].solution[81] = '\0';
    }

    // Now process puzzles in parallel
    unsigned int correctly_solved = 0;
    unsigned int incorrectly_solved = 0;

    NeighborLookup neighbors;
    init_neighbors(&neighbors);

    SolverMethod methods[] = {
        apply_singles_method,
        apply_hidden_singles_method,
        apply_pairs_method,
        apply_triplets_method,
        apply_quadruplets_method,
        apply_pointing_method,
        apply_value_in_one_box_method,
        apply_xwing_method,
        apply_xywing_method
    };
    const int method_count = sizeof(methods) / sizeof(methods[0]);

#pragma omp parallel for reduction(+ : correctly_solved, incorrectly_solved)
    for (size_t i = 0; i < offsets->count; i++)
    {
        uint16_t board[9][9];

        for (size_t cell = 0; cell < 81; ++cell)
        {
            const uint16_t col = cell % 9;
            const uint16_t row = cell / 9;
            char c = puzzles[i].board[cell];
            if (c == '0')
            {
                board[row][col] = 0x1FF;
            }
            else if (c >= '1' && c <= '9')
            {
                board[row][col] = 1 << (c - '1');
            }
        }

        while (true)
        {
            // TODO: It is also possible to keep an iterator to skip
            //       cells already processed. This should speed things up.
            if (apply_singles_method(board, &neighbors))
            {
                // printf("apply_singles_method\n");
                continue;
            }

            if (apply_hidden_singles_method(board, &neighbors))
            {
                // printf("apply_hidden_singles_method\n");
                continue;
            }

            if (apply_pairs_method(board, &neighbors))
            {
                // printf("apply_tuples_method\n");
                continue;
            }

            if (apply_triplets_method(board, &neighbors))
            {
                // printf("apply_tuples_method\n");
                continue;
            }

            if (apply_pointing_method(board, &neighbors))
            {
                // printf("apply_pointing_method\n");
                continue;
            }

            if (apply_xwing_method(board, &neighbors))
            {
                // printf("apply_xwing_method\n");
                continue;
            }

            if (apply_xywing_method(board, &neighbors))
            {
                // printf("apply_xywing_method\n");
                continue;
            }

            if (apply_quadruplets_method(board, &neighbors))
            {
                // printf("apply_tuples_method\n");
                continue;
            }

            if (apply_value_in_one_box_method(board, &neighbors))
            {
                // printf("apply_value_in_one_box_method\n");
                continue;
            }

            if (apply_forcing_chain_method(board, &neighbors))
            {
                // printf("apply_forcing_chain_method\n");
                continue;
            }

            if (apply_forcing_chain2_method(board, &neighbors, methods, method_count))
            {
                // printf("apply_forcing_chain2_method\n");
                continue;
            }

            if (apply_forcing_chain3_method(board, &neighbors, methods, method_count))
            {
                // printf("apply_forcing_chain3_method\n");
                continue;
            }


            break;
        }

        char solved_board[82];
        solved_board[81] = '\0';
        for (size_t cell = 0; cell < 81; ++cell)
        {
            const uint16_t col = cell % 9;
            const uint16_t row = cell / 9;
            uint16_t val = board[row][col];
            if (__builtin_popcount(val) != 1)
            {
                solved_board[cell] = '0';
            }
            else
            {
                solved_board[cell] = '1' + __builtin_ctz(val);
            }
        }

        if (strcmp(solved_board, puzzles[i].solution) == 0)
        {
            correctly_solved++;
        }
        else
        {
            printf("%s,%s\n", solved_board, puzzles[i].solution);
            incorrectly_solved++;
        }
    }

    printf("Correct: %u\n", correctly_solved);
    printf("Incorrect: %u\n", incorrectly_solved);
    printf("Percentage: %.2f%%\n",
           (float)correctly_solved / (correctly_solved + incorrectly_solved) * 100);

    // Cleanup
    fclose(fp);
    free(puzzles);
    free(offsets->offsets);
    free(offsets);

    return 0;
}