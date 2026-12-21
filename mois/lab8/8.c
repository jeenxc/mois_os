#include <stdio.h>
#include <string.h>
#include <time.h>
#include <limits.h>

#define MAX_N 200
#define PRINT_LIMIT 3

static int position[MAX_N];
static int used_col[MAX_N];
static int used_diag1[2 * MAX_N - 1];
static int used_diag2[2 * MAX_N - 1];

static unsigned long long solutions;
static unsigned long long nodes;
static unsigned long long node_limit;
static int stopped;
static int overflowed;
static int n;
static int boards_to_print;

static void print_board(void)
{
    int row, col;

    printf("\nSolution #%llu:\n", solutions);

    for (row = 0; row < n; row++) {
        for (col = 0; col < n; col++) {
            printf("%c ", position[row] == col ? 'Q' : '.');
        }
        printf("\n");
    }
}

static void search_queens(int row)
{
    int col, diag1, diag2;

    if (stopped)
        return;

    if (row == n) {
        if (solutions == ULLONG_MAX) {
            overflowed = 1;
            stopped = 1;
            return;
        }

        solutions++;

        if (boards_to_print > 0) {
            print_board();
            boards_to_print--;
        }
        return;
    }

    for (col = 0; col < n; col++) {
        if (stopped)
            return;

        diag1 = row - col + n - 1;
        diag2 = row + col;

        if (!used_col[col] && !used_diag1[diag1] && !used_diag2[diag2]) {
            if (nodes >= node_limit) {
                stopped = 1;
                return;
            }

            nodes++;

            position[row] = col;
            used_col[col] = 1;
            used_diag1[diag1] = 1;
            used_diag2[diag2] = 1;

            search_queens(row + 1);

            used_col[col] = 0;
            used_diag1[diag1] = 0;
            used_diag2[diag2] = 0;
        }
    }
}

static void solve(int size)
{
    clock_t start, finish;
    double elapsed;

    n = size;
    solutions = 0;
    nodes = 0;
    stopped = 0;
    overflowed = 0;
    boards_to_print = PRINT_LIMIT;

    /* A limit prevents impractically long searches for large boards. */
    node_limit = (n <= 13) ? 10000000ULL : 1000000ULL;

    memset(position, 0, sizeof(position));
    memset(used_col, 0, sizeof(used_col));
    memset(used_diag1, 0, sizeof(used_diag1));
    memset(used_diag2, 0, sizeof(used_diag2));

    printf("\nSearching for solutions on a %d x %d board...\n", n, n);
    printf("Search node limit: %llu\n", node_limit);

    start = clock();
    search_queens(0);
    finish = clock();

    elapsed = (double)(finish - start) / CLOCKS_PER_SEC;

    printf("\n========== RESULTS ==========\n");
    printf("Board size:       %d x %d\n", n, n);
    printf("Solutions found:  %llu\n", solutions);
    printf("Search nodes:     %llu\n", nodes);
    printf("Execution time:   %.6f seconds\n", elapsed);

    if (overflowed) {
        printf("Status: INCOMPLETE (the solution counter overflowed).\n");
    } else if (stopped) {
        printf("Status: INCOMPLETE (the search node limit was reached).\n");
        printf("The displayed number is not necessarily the total number of solutions.\n");
    } else {
        printf("Status: COMPLETE (all possible arrangements were checked).\n");
    }

    if (solutions == 0 && !stopped && !overflowed) {
        printf("No valid arrangements exist for this board size.\n");
    }
}

int main(void)
{
    int input_n;
    char input[64];

    printf("====================================\n");
    printf("           N-QUEENS SOLVER\n");
    printf("====================================\n");
    printf("Enter the board size N (1..%d): ", MAX_N);

    if (fgets(input, sizeof(input), stdin) == NULL) {
        printf("Input error.\n");
        return 1;
    }

    if (sscanf(input, "%d", &input_n) != 1 ||
        input_n < 1 || input_n > MAX_N) {
        printf("Invalid input. N must be an integer from 1 to %d.\n", MAX_N);
        return 1;
    }

    solve(input_n);

    return 0;
}
