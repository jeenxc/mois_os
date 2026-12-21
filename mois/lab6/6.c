
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_N 200
#define MAX_TESTS 20

typedef struct
{
    int n;
    int left[MAX_N];
    int right[MAX_N];
    char name[MAX_N][10];
} Tree;

typedef struct
{
    int n1, n2;
    int mode1, mode2;
} Test;

// Initialize an empty tree
void initTree(Tree *t, int n, char prefix)
{
    int i;

    t->n = n;

    for (i = 0; i < n; i++)
    {
        t->left[i] = -1;
        t->right[i] = -1;

        sprintf(t->name[i], "%c%d", prefix, i + 1);
    }
}

// Add an edge: first child is left, second is right
int addEdge(Tree *t, int parent, int child)
{
    if (parent < 0 || parent >= t->n ||
        child < 0 || child >= t->n)
        return 0;

    if (t->left[parent] == -1)
    {
        t->left[parent] = child;
        return 1;
    }

    if (t->right[parent] == -1)
    {
        t->right[parent] = child;
        return 1;
    }

    return 0;
}

// Create a tree with a predefined structure
void createTree(Tree *t, int n, int mode, char prefix)
{
    int i, parent, side;

    initTree(t, n, prefix);

    for (i = 1; i < n; i++)
    {
        switch (mode)
        {
            case 0:
                // Complete binary tree
                parent = (i - 1) / 2;
                addEdge(t, parent, i);
                break;

            case 1:
                // Left-sided chain
                addEdge(t, i - 1, i);
                break;

            case 2:
                // Right-sided chain
                t->right[i - 1] = i;
                break;

            case 3:
                // Alternating left-right chain
                if (i % 2 == 1)
                    t->left[i - 1] = i;
                else
                    t->right[i - 1] = i;
                break;

            case 4:
                // Complete tree with alternating child order
                parent = (i - 1) / 2;
                side = (i - 1) % 2;

                if (parent % 2 == 0)
                {
                    if (side == 0)
                        t->left[parent] = i;
                    else
                        t->right[parent] = i;
                }
                else
                {
                    if (side == 0)
                        t->right[parent] = i;
                    else
                        t->left[parent] = i;
                }
                break;
        }
    }
}

// Create the original variant 1 trees
void createVariant1(Tree *t1, Tree *t2)
{
    initTree(t1, 7, 'a');
    initTree(t2, 6, 'a');

    // Tree T1
    addEdge(t1, 0, 1);
    addEdge(t1, 0, 2);
    addEdge(t1, 1, 3);
    addEdge(t1, 1, 4);
    addEdge(t1, 2, 5);
    addEdge(t1, 2, 6);

    // Tree T2
    addEdge(t2, 0, 1);
    addEdge(t2, 0, 2);
    addEdge(t2, 1, 3);
    addEdge(t2, 2, 4);
    addEdge(t2, 2, 5);
}

// Preorder traversal
void preorder(Tree *t, int v)
{
    if (v == -1)
        return;

    printf("%s ", t->name[v]);

    preorder(t, t->left[v]);
    preorder(t, t->right[v]);
}

// Inorder traversal
void inorder(Tree *t, int v)
{
    if (v == -1)
        return;

    inorder(t, t->left[v]);

    printf("%s ", t->name[v]);

    inorder(t, t->right[v]);
}

// Postorder traversal
void postorder(Tree *t, int v)
{
    if (v == -1)
        return;

    postorder(t, t->left[v]);
    postorder(t, t->right[v]);

    printf("%s ", t->name[v]);
}

// Generate a structural preorder representation
void serialize(Tree *t, int v, char *result, int *pos)
{
    if (v == -1)
    {
        result[(*pos)++] = '0';
        return;
    }

    result[(*pos)++] = '1';

    serialize(t, t->left[v], result, pos);
    serialize(t, t->right[v], result, pos);
}

// Check whether two ordered binary trees are isomorphic
int isomorphic(Tree *t1, Tree *t2)
{
    char s1[2 * MAX_N + 2];
    char s2[2 * MAX_N + 2];

    int p1 = 0;
    int p2 = 0;

    serialize(t1, 0, s1, &p1);
    serialize(t2, 0, s2, &p2);

    s1[p1] = '\0';
    s2[p2] = '\0';

    return strcmp(s1, s2) == 0;
}

// Calculate tree height
int height(Tree *t, int v)
{
    int leftHeight, rightHeight;

    if (v == -1)
        return 0;

    leftHeight = height(t, t->left[v]);
    rightHeight = height(t, t->right[v]);

    return 1 + (leftHeight > rightHeight
                ? leftHeight : rightHeight);
}

// Check whether a tree is balanced
int checkBalance(Tree *t, int v, int *balanced)
{
    int lh, rh;

    if (v == -1)
        return 0;

    lh = checkBalance(t, t->left[v], balanced);
    rh = checkBalance(t, t->right[v], balanced);

    if (abs(lh - rh) > 1)
        *balanced = 0;

    return 1 + (lh > rh ? lh : rh);
}

// Print a tree sideways
void printTree(Tree *t, int v, int level)
{
    int i;

    if (v == -1)
        return;

    printTree(t, t->right[v], level + 1);

    for (i = 0; i < level; i++)
        printf("    ");

    printf("%s\n", t->name[v]);

    printTree(t, t->left[v], level + 1);
}

// Display all tree information
void displayTree(Tree *t, char treeName)
{
    int balanced = 1;

    printf("\n====================================\n");
    printf("TREE %c\n", treeName);
    printf("====================================\n");

    printf("\nPreorder traversal: ");
    preorder(t, 0);

    printf("\nInorder traversal: ");
    inorder(t, 0);

    printf("\nPostorder traversal: ");
    postorder(t, 0);

    printf("\n\nTree height: %d", height(t, 0));

    checkBalance(t, 0, &balanced);

    printf("\nBalanced: %s\n",
           balanced ? "YES" : "NO");

    printf("\nTree structure:\n");
    printTree(t, 0, 0);
}

// Display the result of an isomorphism check
void compareTrees(Tree *t1, Tree *t2)
{
    printf("\n====================================\n");
    printf("ISOMORPHISM CHECK\n");
    printf("====================================\n");

    if (isomorphic(t1, t2))
        printf("Result: TREES ARE ISOMORPHIC\n");
    else
        printf("Result: TREES ARE NOT ISOMORPHIC\n");
}

// Demonstrate how to modify variant 1
void demonstrateModification(void)
{
    Tree t1, t2;
    int balanced = 1;

    createVariant1(&t1, &t2);

    printf("\n====================================\n");
    printf("TREE MODIFICATION\n");
    printf("====================================\n");

    printf("\nOriginal trees are not isomorphic.\n");

    printf("\nModification:\n");
    printf("Add a new vertex g to vertex b in T2.\n");
    printf("New edge: (b, g)\n");

    // Add the new vertex g
    t2.name[6][0] = 'g';
    t2.name[6][1] = '\0';
    t2.n = 7;

    addEdge(&t2, 1, 6);

    printf("\nModified tree T2:\n");
    printTree(&t2, 0, 0);

    printf("\nNew height of T2: %d\n", height(&t2, 0));

    checkBalance(&t2, 0, &balanced);

    printf("Balanced: %s\n",
           balanced ? "YES" : "NO");

    printf("\nChecking again...\n");

    compareTrees(&t1, &t2);
}

// Test configurations
Test tests[MAX_TESTS] =
{
    {0, 0, 0, 0},       // 1: Original variant
    {7, 7, 0, 0},       // 2: Identical complete trees
    {10, 10, 1, 1},     // 3: Left chains
    {15, 15, 0, 1},     // 4: Complete vs chain
    {20, 20, 3, 3},     // 5: Alternating chains
    {31, 31, 4, 0},     // 6: Different child order
    {50, 50, 0, 0},     // 7: Complete trees
    {50, 50, 1, 2},     // 8: Left vs right chains
    {75, 75, 3, 3},     // 9: Large alternating chains
    {100, 99, 0, 0},    // 10: Different vertex counts
    {100, 100, 0, 0},   // 11: Identical structures
    {120, 120, 1, 1},   // 12: Long chains
    {127, 127, 0, 3},   // 13: Complete vs alternating
    {150, 150, 4, 4},   // 14: Alternating child order
    {150, 150, 0, 4},   // 15: Different structures
    {200, 200, 1, 1},   // 16: Maximum left chains
    {200, 199, 0, 0},   // 17: 200 vs 199 vertices
    {200, 200, 3, 1},   // 18: Different chains
    {200, 200, 0, 0},   // 19: Maximum complete trees
    {200, 200, 4, 4}    // 20: Maximum alternating trees
};

// Run selected test
void runTest(int number)
{
    Tree t1, t2;
    Test test;

    if (number == 1)
    {
        createVariant1(&t1, &t2);
    }
    else
    {
        test = tests[number - 1];

        createTree(&t1, test.n1,
                   test.mode1, 'A');

        createTree(&t2, test.n2,
                   test.mode2, 'B');
    }

    printf("\n====================================\n");
    printf("TEST %d\n", number);
    printf("====================================\n");

    displayTree(&t1, '1');
    displayTree(&t2, '2');

    compareTrees(&t1, &t2);
}

// Main menu
int main(void)
{
    int choice;

    while (1)
    {
        printf("\n====================================\n");
        printf("       BINARY TREE ISOMORPHISM\n");
        printf("====================================\n");

        printf("\nSelect a test:\n\n");

        printf(" 1. Original variant 1 (7 and 6 vertices)\n");
        printf(" 2. Identical complete trees (7 vertices)\n");
        printf(" 3. Left-sided chains (10 vertices)\n");
        printf(" 4. Complete tree vs chain (15 vertices)\n");
        printf(" 5. Alternating chains (20 vertices)\n");
        printf(" 6. Different child order (31 vertices)\n");
        printf(" 7. Complete trees (50 vertices)\n");
        printf(" 8. Left chain vs right chain (50 vertices)\n");
        printf(" 9. Alternating chains (75 vertices)\n");
        printf("10. Different vertex counts (100 and 99)\n");
        printf("11. Identical trees (100 vertices)\n");
        printf("12. Long chains (120 vertices)\n");
        printf("13. Complete vs alternating (127 vertices)\n");
        printf("14. Alternating child order (150 vertices)\n");
        printf("15. Different structures (150 vertices)\n");
        printf("16. Maximum left chains (200 vertices)\n");
        printf("17. 200 vs 199 vertices\n");
        printf("18. Different chains (200 vertices)\n");
        printf("19. Maximum complete trees (200 vertices)\n");
        printf("20. Maximum alternating trees (200 vertices)\n");

        printf(" 0. Exit\n");

        printf("\nYour choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input!\n");

            while (getchar() != '\n')
                ;

            continue;
        }

        if (choice == 0)
        {
            printf("\nProgram terminated.\n");
            break;
        }

        if (choice >= 1 && choice <= 20)
        {
            runTest(choice);
        }
        else if (choice == 21)
        {
            demonstrateModification();
        }
        else
        {
            printf("\nInvalid menu option!\n");
        }
    }

    return 0;
}