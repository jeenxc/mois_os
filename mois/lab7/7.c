#include <stdio.h>
#include <stdlib.h>

#define N 6
#define TEST_COUNT 20

typedef struct
{
    const char *name;
    int p[N];
} TestCase;

TestCase tests[TEST_COUNT] =
{
    {"Original variant 1",             {3, 5, 4, 2, 6, 1}},
    {"Identity permutation",           {1, 2, 3, 4, 5, 6}},
    {"One transposition (1 2)",         {2, 1, 3, 4, 5, 6}},
    {"Two disjoint transpositions",     {2, 1, 4, 3, 5, 6}},
    {"One 3-cycle (1 2 3)",             {2, 3, 1, 4, 5, 6}},
    {"One 6-cycle (1 2 3 4 5 6)",       {2, 3, 4, 5, 6, 1}},
    {"Two disjoint 3-cycles",           {2, 3, 1, 5, 6, 4}},
    {"A transposition and a 3-cycle",   {2, 1, 4, 5, 3, 6}},
    {"One 4-cycle (1 2 3 4)",           {2, 3, 4, 1, 5, 6}},
    {"Reverse 6-cycle",                 {6, 1, 2, 3, 4, 5}},
    {"One transposition (2 3)",         {1, 3, 2, 4, 5, 6}},
    {"One transposition (3 4)",         {1, 2, 4, 3, 5, 6}},
    {"One transposition (4 5)",         {1, 2, 3, 5, 4, 6}},
    {"One transposition (5 6)",         {1, 2, 3, 4, 6, 5}},
    {"One transposition (1 3)",         {3, 2, 1, 4, 5, 6}},
    {"One transposition (2 4)",         {1, 4, 3, 2, 5, 6}},
    {"One 5-cycle (1 2 3 4 5)",         {2, 3, 4, 5, 1, 6}},
    {"A 3-cycle and a transposition",   {2, 3, 1, 5, 4, 6}},
    {"Another 6-cycle",                 {3, 4, 5, 6, 2, 1}},
    {"Two disjoint 3-cycles (variant)", {4, 1, 6, 2, 3, 5}}
};

int gcd(int a, int b)
{
    while (b != 0)
    {
        int r = a % b;
        a = b;
        b = r;
    }
    return a;
}

int lcm(int a, int b)
{
    return (a / gcd(a, b)) * b;
}

void printPermutation(const int p[])
{
    int i;

    printf("[ ");
    for (i = 0; i < N; i++)
        printf("%d ", p[i]);
    printf("]\n");
}

void printCyclesAndOrder(const int p[])
{
    int visited[N] = {0};
    int cycles[N][N];
    int lengths[N];
    int cycleCount = 0;
    int order = 1;
    int i, j;

    printf("\nDisjoint cycle decomposition:\n");

    for (i = 0; i < N; i++)
    {
        if (!visited[i])
        {
            int current = i;
            int length = 0;

            while (!visited[current])
            {
                visited[current] = 1;
                cycles[cycleCount][length++] = current + 1;
                current = p[current] - 1;
            }

            lengths[cycleCount] = length;
            cycleCount++;
        }
    }

    for (i = 0; i < cycleCount; i++)
    {
        if (lengths[i] == 1)
            continue;

        printf("(");
        for (j = 0; j < lengths[i]; j++)
        {
            printf("%d", cycles[i][j]);
            if (j + 1 < lengths[i])
                printf(" ");
        }
        printf(") ");
    }

    if (cycleCount == N)
        printf("Identity permutation");

    printf("\n");

    for (i = 0; i < cycleCount; i++)
        order = lcm(order, lengths[i]);

    printf("Order of the permutation: %d\n", order);
}

void printTranspositions(const int p[])
{
    int visited[N] = {0};
    int transpositionCount = 0;
    int i, j;

    printf("\nTransposition decomposition:\n");

    for (i = 0; i < N; i++)
    {
        if (!visited[i])
        {
            int cycle[N];
            int length = 0;
            int current = i;

            while (!visited[current])
            {
                visited[current] = 1;
                cycle[length++] = current + 1;
                current = p[current] - 1;
            }

            if (length > 1)
            {
                /*
                   For a cycle (a1 a2 ... ak), print:
                   (a1 ak)(a1 a(k-1)) ... (a1 a2)
                */
                for (j = length - 1; j >= 1; j--)
                {
                    printf("(%d %d) ", cycle[0], cycle[j]);
                    transpositionCount++;
                }
            }
        }
    }

    if (transpositionCount == 0)
        printf("Identity permutation (no transpositions)");

    printf("\n");
    printf("Number of transpositions: %d\n", transpositionCount);
    printf("Parity by transpositions: %s\n",
           (transpositionCount % 2 == 0) ? "EVEN" : "ODD");
}

void countInversions(const int p[])
{
    int inversions = 0;
    int i, j;

    for (i = 0; i < N; i++)
    {
        for (j = i + 1; j < N; j++)
        {
            if (p[i] > p[j])
                inversions++;
        }
    }

    printf("\nNumber of inversions: %d\n", inversions);
    printf("Parity by inversions: %s\n",
           (inversions % 2 == 0) ? "EVEN" : "ODD");
}

int validatePermutation(const int p[])
{
    int seen[N + 1] = {0};
    int i;

    for (i = 0; i < N; i++)
    {
        if (p[i] < 1 || p[i] > N || seen[p[i]])
            return 0;

        seen[p[i]] = 1;
    }

    return 1;
}

void analyzePermutation(const int p[], const char *name)
{
    printf("\n==================================================\n");
    printf("TEST: %s\n", name);
    printf("==================================================\n");

    printf("Permutation: ");
    printPermutation(p);

    if (!validatePermutation(p))
    {
        printf("Error: this is not a valid permutation.\n");
        return;
    }

    printCyclesAndOrder(p);
    printTranspositions(p);
    countInversions(p);

    printf("\n==================================================\n");
}

void showMenu(void)
{
    int i;

    printf("\n============================================\n");
    printf("       PERMUTATION ANALYSIS - LAB 7\n");
    printf("============================================\n");

    printf("\nSelect a test:\n\n");

    for (i = 0; i < TEST_COUNT; i++)
        printf(" %2d. %s\n", i + 1, tests[i].name);

    printf("\n  0. Exit\n");
    printf("\n============================================\n");
    printf("Your choice: ");
}

int main(void)
{
    int choice;

    while (1)
    {
        showMenu();

        if (scanf("%d", &choice) != 1)
        {
            printf("\nInvalid input. Please enter a number.\n");

            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF)
                ;

            continue;
        }

        if (choice == 0)
        {
            printf("\nProgram finished.\n");
            break;
        }

        if (choice < 1 || choice > TEST_COUNT)
        {
            printf("\nInvalid choice. Select a number from 0 to %d.\n",
                   TEST_COUNT);
            continue;
        }

        analyzePermutation(tests[choice - 1].p,
                           tests[choice - 1].name);
    }

    return 0;
}
