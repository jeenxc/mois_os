#include <stdio.h>
#include <stdlib.h>

#define MAX_VERTICES 200
#define MAX_EDGES (MAX_VERTICES * (MAX_VERTICES - 1) / 2)
#define INF 1000000000

#define CHAIN 1
#define STAR 2
#define CYCLE 3
#define SPARSE 4
#define DENSE 5
#define EQUAL 6
#define DISCONNECTED 7
#define COMPLETE 8

typedef struct
{
    int u;
    int v;
    int weight;
} Edge;

typedef struct
{
    int n;
    int type;
    const char *description;
} Test;

Edge edges[MAX_EDGES];
int graph[MAX_VERTICES][MAX_VERTICES];
int edgeCount = 0;
int n;
int specialTest = 0;

char letters[] = {'a', 'b', 'c', 'd', 'e', 'f', 'g'};

Test tests[20] =
{
    {7, 0, "Variant 1 - original graph"},
    {7, CHAIN, "Linear graph"},
    {10, STAR, "Star graph"},
    {10, CYCLE, "Cycle graph"},
    {20, SPARSE, "Sparse graph"},
    {20, EQUAL, "Graph with equal edge weights"},
    {30, EQUAL, "Graph with many equal weights"},
    {30, DENSE, "Dense graph"},
    {50, SPARSE, "Sparse graph"},
    {50, COMPLETE, "Complete graph"},
    {75, DENSE, "Medium-density graph"},
    {100, CHAIN, "Linear graph"},
    {100, SPARSE, "Sparse graph"},
    {150, SPARSE, "Sparse graph"},
    {150, DENSE, "Dense graph"},
    {200, CHAIN, "Linear graph"},
    {200, STAR, "Star graph"},
    {200, SPARSE, "Sparse graph"},
    {20, DISCONNECTED, "Disconnected graph"},
    {200, COMPLETE, "Maximum-size complete graph"}
};

// Вывод имени вершины
void printVertex(int v)
{
    if (specialTest)
        printf("%c", letters[v]);
    else
        printf("V%d", v + 1);
}

// Добавление ребра
void addEdge(int u, int v, int w)
{
    if (u == v || graph[u][v] != INF)
        return;

    graph[u][v] = w;
    graph[v][u] = w;

    edges[edgeCount].u = u;
    edges[edgeCount].v = v;
    edges[edgeCount].weight = w;

    edgeCount++;
}

// Очистка графа
void clearGraph()
{
    int i, j;

    edgeCount = 0;

    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
        {
            graph[i][j] = INF;
        }
    }
}

// Создание исходного графа варианта 1
void createVariant1()
{
    addEdge(0, 1, 3);
    addEdge(0, 4, 2);
    addEdge(0, 6, 8);
    addEdge(1, 2, 6);
    addEdge(1, 3, 1);
    addEdge(2, 3, 4);
    addEdge(2, 5, 5);
    addEdge(3, 4, 2);
    addEdge(4, 5, 4);
    addEdge(5, 6, 3);
}

// Создание остальных тестовых графов
void generateGraph(int type)
{
    int i, j;

    switch (type)
    {
        case CHAIN:
            for (i = 0; i < n - 1; i++)
                addEdge(i, i + 1, 1 + i % 10);
            break;

        case STAR:
            for (i = 1; i < n; i++)
                addEdge(0, i, 1 + i % 10);
            break;

        case CYCLE:
            for (i = 0; i < n - 1; i++)
                addEdge(i, i + 1, 1 + i % 10);

            addEdge(n - 1, 0, 5);
            break;

        case SPARSE:
            for (i = 0; i < n - 1; i++)
                addEdge(i, i + 1, 1 + (i * 3) % 20);

            for (i = 0; i < n; i++)
            {
                if (i + 2 < n)
                    addEdge(i, i + 2, 2 + (i * 7) % 20);

                if (i + 7 < n)
                    addEdge(i, i + 7, 3 + (i * 5) % 20);
            }
            break;

        case DENSE:
        case COMPLETE:
            for (i = 0; i < n; i++)
            {
                for (j = i + 1; j < n; j++)
                {
                    int w = 1 + (i * 7 + j * 11) % 50;
                    addEdge(i, j, w);
                }
            }
            break;

        case EQUAL:
            for (i = 0; i < n - 1; i++)
                addEdge(i, i + 1, 5);

            for (i = 0; i < n; i++)
            {
                if (i + 2 < n)
                    addEdge(i, i + 2, 5);

                if (i + 5 < n)
                    addEdge(i, i + 5, 5);
            }
            break;

        case DISCONNECTED:
            for (i = 0; i < n - 1; i++)
            {
                if (i != n / 2 - 1)
                    addEdge(i, i + 1, 1 + i % 10);
            }
            break;
    }
}

// Алгоритм Прима
int prim()
{
    int used[MAX_VERTICES] = {0};
    int minCost[MAX_VERTICES];
    int parent[MAX_VERTICES];

    int total = 0;
    int i, j;

    for (i = 0; i < n; i++)
    {
        minCost[i] = INF;
        parent[i] = -1;
    }

    minCost[0] = 0;

    printf("\n========== PRIM ALGORITHM ==========\n");

    for (i = 0; i < n; i++)
    {
        int v = -1;

        for (j = 0; j < n; j++)
        {
            if (!used[j] &&
                (v == -1 || minCost[j] < minCost[v]))
            {
                v = j;
            }
        }

        if (v == -1 || minCost[v] == INF)
        {
            printf("Graph is disconnected!\n");
            return -1;
        }

        used[v] = 1;

        if (parent[v] != -1)
        {
            printVertex(parent[v]);
            printf(" - ");
            printVertex(v);

            printf(" : %d\n", minCost[v]);

            total += minCost[v];
        }

        for (j = 0; j < n; j++)
        {
            if (!used[j] && graph[v][j] < minCost[j])
            {
                minCost[j] = graph[v][j];
                parent[j] = v;
            }
        }
    }

    printf("Total weight: %d\n", total);

    return total;
}

// Сравнение рёбер для сортировки
int compareEdges(const void *a, const void *b)
{
    Edge *e1 = (Edge *)a;
    Edge *e2 = (Edge *)b;

    if (e1->weight < e2->weight)
        return -1;

    if (e1->weight > e2->weight)
        return 1;

    return 0;
}

// Поиск представителя множества
int find(int parent[], int v)
{
    if (parent[v] != v)
        parent[v] = find(parent, parent[v]);

    return parent[v];
}

// Объединение множеств
void unite(int parent[], int rank[], int a, int b)
{
    a = find(parent, a);
    b = find(parent, b);

    if (rank[a] < rank[b])
        parent[a] = b;

    else if (rank[a] > rank[b])
        parent[b] = a;

    else
    {
        parent[b] = a;
        rank[a]++;
    }
}

// Алгоритм Крускала
int kruskal()
{
    Edge sorted[MAX_EDGES];

    int parent[MAX_VERTICES];
    int rank[MAX_VERTICES] = {0};

    int total = 0;
    int count = 0;
    int i;

    for (i = 0; i < edgeCount; i++)
        sorted[i] = edges[i];

    qsort(sorted, edgeCount, sizeof(Edge), compareEdges);

    for (i = 0; i < n; i++)
        parent[i] = i;

    printf("\n========== KRUSKAL ALGORITHM ==========\n");

    for (i = 0; i < edgeCount && count < n - 1; i++)
    {
        int u = sorted[i].u;
        int v = sorted[i].v;

        if (find(parent, u) != find(parent, v))
        {
            printVertex(u);
            printf(" - ");
            printVertex(v);

            printf(" : %d\n", sorted[i].weight);

            unite(parent, rank, u, v);

            total += sorted[i].weight;
            count++;
        }
    }

    if (count != n - 1)
    {
        printf("Graph is disconnected!\n");
        return -1;
    }

    printf("Total weight: %d\n", total);

    return total;
}

// Запуск выбранного теста
void runTest(int number)
{
    int resultPrim;
    int resultKruskal;

    n = tests[number].n;
    specialTest = (number == 0);

    clearGraph();

    if (number == 0)
        createVariant1();
    else
        generateGraph(tests[number].type);

    printf("\n====================================\n");
    printf("TEST %d: %s\n", number + 1,
           tests[number].description);

    printf("Vertices: %d\n", n);
    printf("Edges: %d\n", edgeCount);

    resultPrim = prim();
    resultKruskal = kruskal();

    printf("\n========== COMPARISON ==========\n");

    if (resultPrim == -1 && resultKruskal == -1)
    {
        printf("Both algorithms detected a disconnected graph.\n");
    }
    else if (resultPrim == resultKruskal)
    {
        printf("Results are identical!\n");
        printf("Minimum spanning tree weight: %d\n",
               resultPrim);
    }
    else
    {
        printf("Results are different!\n");
    }

    printf("====================================\n");
}

// Главное меню
void menu()
{
    int choice;
    int i;

    do
    {
        printf("\n");
        printf("====================================\n");
        printf("     MINIMUM SPANNING TREE TESTS\n");
        printf("====================================\n");

        for (i = 0; i < 20; i++)
        {
            printf("%2d. %s (vertices: %d)\n",
                   i + 1,
                   tests[i].description,
                   tests[i].n);
        }

        printf(" 0. Exit\n");

        printf("\nSelect test: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input!\n");
            return;
        }

        if (choice >= 1 && choice <= 20)
        {
            runTest(choice - 1);
        }
        else if (choice == 0)
        {
            printf("Program finished.\n");
        }
        else
        {
            printf("Invalid test number!\n");
        }

    } while (choice != 0);
}

// Главная функция
int main()
{
    menu();

    return 0;
}
