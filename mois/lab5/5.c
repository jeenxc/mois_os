#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VERTICES 200
#define MAX_EDGES (MAX_VERTICES * (MAX_VERTICES - 1) / 2)
#define TEST_COUNT 20

typedef struct { int u, v; } Edge;
typedef struct {
    int n;
    int adj[MAX_VERTICES][MAX_VERTICES];
} Graph;

static const char *test_names[TEST_COUNT] = {
    "Original Variant 1 graphs",
    "Cyclic graph",
    "Complete graph (5 vertices)",
    "Two cycles with a one-way connection",
    "Star graph",
    "Two cycles connected by a bridge",
    "Linear graph (10 vertices)",
    "Cycle with a tail",
    "Multiple connected components",
    "Linear graph (20 vertices)",
    "Large cyclic graph (20 vertices)",
    "Large star graph (25 vertices)",
    "Three separate cycles",
    "Linear graph (50 vertices)",
    "Large cyclic graph (50 vertices)",
    "Grid graph (5 x 10)",
    "Graph with 100 vertices and additional chords",
    "Linear graph (120 vertices)",
    "Graph with 150 vertices and additional chords",
    "Maximum-size graph (200 vertices)"
};

static void add_edge(Graph *g, int u, int v, int directed)
{
    if (u < 0 || v < 0 || u >= g->n || v >= g->n || u == v) return;
    g->adj[u][v] = 1;
    if (!directed) g->adj[v][u] = 1;
}

static void add_cycle(Graph *g, int start, int count, int directed)
{
    if (count < 2) return;
    for (int i = 0; i < count; ++i)
        add_edge(g, start + i, start + (i + 1) % count, directed);
}

static void generate_test_graph(Graph *g, int test_no, int directed)
{
    static const int sizes[TEST_COUNT] = {
        5, 6, 5, 8, 7, 8, 10, 8, 9, 20,
        20, 25, 12, 50, 50, 50, 100, 120, 150, 200
    };
    int t = test_no - 1;
    g->n = sizes[t];
    memset(g->adj, 0, sizeof(g->adj));

    if (directed) {
        switch (test_no) {
        case 1: /* Original directed graph from Variant 1. */
            add_edge(g, 0, 1, 1); /* A -> B */
            add_edge(g, 0, 3, 1); /* A -> D */
            add_edge(g, 1, 4, 1); /* B -> E */
            add_edge(g, 2, 0, 1); /* C -> A */
            add_edge(g, 2, 1, 1); /* C -> B */
            add_edge(g, 2, 3, 1); /* C -> D */
            add_edge(g, 4, 2, 1); /* E -> C */
            break;
        case 7:
        case 10:
        case 14:
        case 18:
            for (int i = 0; i + 1 < g->n; ++i) add_edge(g, i, i + 1, 1);
            break;
        case 2: case 11: case 15: case 20:
            add_cycle(g, 0, g->n, 1);
            break;
        case 3:
            for (int i = 0; i < g->n; ++i)
                for (int j = 0; j < g->n; ++j)
                    if (i != j) add_edge(g, i, j, 1);
            break;
        case 4:
            add_cycle(g, 0, 3, 1); add_cycle(g, 4, 4, 1);
            add_edge(g, 2, 4, 1); /* one-way connection */
            break;
        case 5:
            for (int i = 1; i < g->n; ++i) add_edge(g, 0, i, 1);
            break;
        case 6:
            for (int i = 0; i + 1 < g->n; ++i) {
                add_edge(g, i, i + 1, 1); add_edge(g, i + 1, i, 1);
            }
            break;
        case 8:
            add_cycle(g, 0, 5, 1);
            for (int i = 5; i + 1 < g->n; ++i) add_edge(g, i, i + 1, 1);
            add_edge(g, 4, 5, 1);
            break;
        case 9:
            add_cycle(g, 0, 3, 1); add_cycle(g, 3, 3, 1);
            add_cycle(g, 6, 3, 1);
            add_edge(g, 2, 3, 1); add_edge(g, 5, 6, 1);
            break;
        case 12:
            for (int i = 1; i < g->n; ++i) {
                add_edge(g, 0, i, 1);
                if (i % 2 == 0) add_edge(g, i, 0, 1);
            }
            break;
        case 13:
            add_cycle(g, 0, 4, 1); add_cycle(g, 4, 4, 1); add_cycle(g, 8, 4, 1);
            break;
        case 16: /* directed grid, edges point right and down */
            for (int r = 0; r < 5; ++r) for (int c = 0; c < 10; ++c) {
                int v = r * 10 + c;
                if (c < 9) add_edge(g, v, v + 1, 1);
                if (r < 4) add_edge(g, v, v + 10, 1);
            }
            break;
        case 17:
            add_cycle(g, 0, g->n, 1);
            for (int i = 0; i < g->n; i += 10) add_edge(g, i, (i + 20) % g->n, 1);
            break;
        case 19:
            add_cycle(g, 0, g->n, 1);
            for (int i = 0; i < g->n; i += 5) add_edge(g, i, (i + 2) % g->n, 1);
            break;
        }
    } else {
        switch (test_no) {
        case 1: /* Original undirected graph from Variant 1. */
            g->n = 6;
            add_edge(g, 0, 1, 0); add_edge(g, 0, 2, 0);
            add_edge(g, 1, 3, 0); add_edge(g, 2, 3, 0);
            add_edge(g, 3, 4, 0); add_edge(g, 3, 5, 0);
            add_edge(g, 4, 5, 0);
            break;
        case 7: case 10: case 14: case 18:
            for (int i = 0; i + 1 < g->n; ++i) add_edge(g, i, i + 1, 0);
            break;
        case 2: case 11: case 15: case 20:
            add_cycle(g, 0, g->n, 0);
            break;
        case 3:
            for (int i = 0; i < g->n; ++i)
                for (int j = i + 1; j < g->n; ++j) add_edge(g, i, j, 0);
            break;
        case 4:
            add_cycle(g, 0, 4, 0); add_cycle(g, 4, 4, 0);
            break;
        case 5:
        case 12:
            for (int i = 1; i < g->n; ++i) add_edge(g, 0, i, 0);
            break;
        case 6:
            add_cycle(g, 0, 3, 0); add_cycle(g, 4, 4, 0);
            add_edge(g, 3, 4, 0);
            break;
        case 8:
            add_cycle(g, 0, 5, 0);
            for (int i = 5; i + 1 < g->n; ++i) add_edge(g, i, i + 1, 0);
            add_edge(g, 4, 5, 0);
            break;
        case 9:
            add_cycle(g, 0, 3, 0); add_cycle(g, 3, 3, 0);
            add_edge(g, 6, 7, 0); add_edge(g, 7, 8, 0);
            break;
        case 13:
            add_cycle(g, 0, 4, 0); add_cycle(g, 4, 4, 0); add_cycle(g, 8, 4, 0);
            break;
        case 16: /* 5 x 10 grid */
            for (int r = 0; r < 5; ++r) for (int c = 0; c < 10; ++c) {
                int v = r * 10 + c;
                if (c < 9) add_edge(g, v, v + 1, 0);
                if (r < 4) add_edge(g, v, v + 10, 0);
            }
            break;
        case 17: case 19:
            add_cycle(g, 0, g->n, 0);
            for (int i = 0; i < g->n; i += (test_no == 17 ? 10 : 5))
                add_edge(g, i, (i + 2) % g->n, 0);
            break;
        }
    }
}

static void print_vertex(int v) { printf("V%d", v + 1); }

/* Kosaraju's algorithm: strongly connected components. */
static void dfs_finish(const Graph *g, int v, int *visited, int *order, int *count)
{
    visited[v] = 1;
    for (int to = 0; to < g->n; ++to)
        if (g->adj[v][to] && !visited[to]) dfs_finish(g, to, visited, order, count);
    order[(*count)++] = v;
}

static void dfs_transposed(const Graph *g, int v, int *visited, int *component, int verbose)
{
    visited[v] = 1;
    component[v] = 1;
    if (verbose) { print_vertex(v); printf(" "); }
    for (int to = 0; to < g->n; ++to)
        if (g->adj[to][v] && !visited[to]) dfs_transposed(g, to, visited, component, verbose);
}

static int strongly_connected_components(const Graph *g, int verbose)
{
    int visited[MAX_VERTICES] = {0}, order[MAX_VERTICES], count = 0;
    int component[MAX_VERTICES] = {0}, scc_count = 0;
    for (int i = 0; i < g->n; ++i)
        if (!visited[i]) dfs_finish(g, i, visited, order, &count);
    memset(visited, 0, sizeof(visited));
    if (verbose) printf("\nStrongly connected components:\n");
    for (int i = count - 1; i >= 0; --i) {
        int v = order[i];
        if (!visited[v]) {
            ++scc_count;
            if (verbose) printf("Component %d: { ", scc_count);
            dfs_transposed(g, v, visited, component, verbose);
            if (verbose) printf("}\n");
        }
    }
    if (verbose) printf("Total strongly connected components: %d\n", scc_count);
    return scc_count;
}

/* Tarjan's DFS for biconnected components, articulation points and bridges. */
static Edge edge_stack[MAX_EDGES + 1];
static int stack_top, discovery[MAX_VERTICES], low[MAX_VERTICES];
static int parent_vertex[MAX_VERTICES], articulation[MAX_VERTICES], timer_value;
static int bridge_count, block_count;

static void push_edge(int u, int v)
{
    if (stack_top < MAX_EDGES) edge_stack[stack_top++] = (Edge){u, v};
}

static void print_block_until(int u, int v, int verbose)
{
    int in_block[MAX_VERTICES] = {0};
    Edge block_edges[MAX_EDGES];
    int edge_count = 0;
    while (stack_top > 0) {
        Edge e = edge_stack[--stack_top];
        block_edges[edge_count++] = e;
        in_block[e.u] = in_block[e.v] = 1;
        if ((e.u == u && e.v == v) || (e.u == v && e.v == u)) break;
    }
    ++block_count;
    if (verbose) {
        printf("Biconnected component %d: vertices { ", block_count);
        int first = 1;
        for (int i = 0; i < MAX_VERTICES; ++i) if (in_block[i]) {
            if (!first) printf(", ");
            print_vertex(i);
            first = 0;
        }
        printf(" }, edges: ");
        for (int i = 0; i < edge_count; ++i) {
            if (i) printf(", ");
            printf("("); print_vertex(block_edges[i].u); printf(", ");
            print_vertex(block_edges[i].v); printf(")");
        }
        printf("\n");
    }
}

static void biconnected_dfs(const Graph *g, int u, int verbose)
{
    int children = 0;
    discovery[u] = low[u] = ++timer_value;
    for (int v = 0; v < g->n; ++v) {
        if (!g->adj[u][v]) continue;
        if (!discovery[v]) {
            ++children;
            parent_vertex[v] = u;
            push_edge(u, v);
            biconnected_dfs(g, v, verbose);
            if (low[v] < low[u]) low[u] = low[v];
            if (low[v] >= discovery[u]) {
                if (parent_vertex[u] != -1 || children > 1) articulation[u] = 1;
                print_block_until(u, v, verbose);
            }
            if (low[v] > discovery[u]) {
                ++bridge_count;
                if (verbose) {
                    printf("Bridge: ("); print_vertex(u); printf(", ");
                    print_vertex(v); printf(")\n");
                }
            }
        } else if (v != parent_vertex[u] && discovery[v] < discovery[u]) {
            if (discovery[v] < low[u]) low[u] = discovery[v];
            push_edge(u, v);
        }
    }
}

static void biconnected_components(const Graph *g, int verbose)
{
    memset(discovery, 0, sizeof(discovery));
    memset(low, 0, sizeof(low));
    memset(articulation, 0, sizeof(articulation));
    for (int i = 0; i < MAX_VERTICES; ++i) parent_vertex[i] = -1;
    stack_top = timer_value = bridge_count = block_count = 0;

    if (verbose) printf("\nBiconnected components:\n");
    for (int i = 0; i < g->n; ++i) {
        if (!discovery[i]) {
            biconnected_dfs(g, i, verbose);
            if (stack_top > 0) { /* Safety flush for any remaining DFS edges. */
                ++block_count;
                if (verbose) {
                    printf("Biconnected component %d contains remaining DFS edges.\n", block_count);
                }
                stack_top = 0;
            }
            if (verbose) {
                int has_edge = 0;
                for (int j = 0; j < g->n; ++j) if (g->adj[i][j]) has_edge = 1;
                if (!has_edge) { ++block_count; printf("Biconnected component %d: isolated vertex { ", block_count); print_vertex(i); printf(" }\n"); }
            } else {
                int has_edge = 0;
                for (int j = 0; j < g->n; ++j) if (g->adj[i][j]) has_edge = 1;
                if (!has_edge) ++block_count;
            }
        }
    }
    if (verbose) {
        printf("Articulation points: ");
        int found = 0;
        for (int i = 0; i < g->n; ++i) if (articulation[i]) {
            if (found) printf(", ");
            print_vertex(i);
            found = 1;
        }
        if (!found) printf("none");
        printf("\nBridges: ");
        if (!bridge_count) printf("none");
        printf("\nTotal biconnected components: %d\n", block_count);
    }
}

static void print_graph(const Graph *g, int directed)
{
    printf("Vertices: %d\nEdges: ", g->n);
    int first = 1;
    for (int i = 0; i < g->n; ++i) for (int j = 0; j < g->n; ++j) {
        if (g->adj[i][j] && (directed || i < j)) {
            if (!first) printf(", ");
            printf("("); print_vertex(i); printf(", "); print_vertex(j); printf(")");
            first = 0;
        }
    }
    if (first) printf("no edges");
    printf("\n");
}

static void run_directed_test(int test_no, int verbose)
{
    Graph g;
    generate_test_graph(&g, test_no, 1);
    printf("\n=== TEST %d: %s ===\n", test_no, test_names[test_no - 1]);
    if (verbose) { printf("Directed graph:\n"); print_graph(&g, 1); }
    int count = strongly_connected_components(&g, verbose);
    if (!verbose) printf("Test %2d | vertices: %3d | SCCs: %3d\n", test_no, g.n, count);
}

static void run_undirected_test(int test_no, int verbose)
{
    Graph g;
    generate_test_graph(&g, test_no, 0);
    printf("\n=== TEST %d: %s ===\n", test_no, test_names[test_no - 1]);
    if (verbose) { printf("Undirected graph:\n"); print_graph(&g, 0); }
    biconnected_components(&g, verbose);
    if (!verbose) {
        int ap = 0; for (int i = 0; i < g.n; ++i) ap += articulation[i] != 0;
        printf("Test %2d | vertices: %3d | blocks: %3d | articulation points: %3d | bridges: %3d\n",
               test_no, g.n, block_count, ap, bridge_count);
    }
}

int main(void)
{
    int choice;

    do {
        printf("\n====================================\n");
        printf("       GRAPH CONNECTIVITY TESTS\n");
        printf("====================================\n");
        printf("\nSelect a test:\n\n");

        printf(" 1. Original variant (5 / 6 vertices)\n");
        printf(" 2. Cyclic graph\n");
        printf(" 3. Complete graph (5 vertices)\n");
        printf(" 4. Two cycles with a one-way connection\n");
        printf(" 5. Star graph\n");
        printf(" 6. Two cycles connected by a bridge\n");
        printf(" 7. Linear graph (10 vertices)\n");
        printf(" 8. Cycle with a tail\n");
        printf(" 9. Multiple connected components\n");
        printf("10. Linear graph (20 vertices)\n");
        printf("11. Large cyclic graph (20 vertices)\n");
        printf("12. Large star graph (25 vertices)\n");
        printf("13. Three separate cycles\n");
        printf("14. Linear graph (50 vertices)\n");
        printf("15. Large cyclic graph (50 vertices)\n");
        printf("16. Grid graph (5 x 10)\n");
        printf("17. Graph with 100 vertices and additional chords\n");
        printf("18. Linear graph (120 vertices)\n");
        printf("19. Graph with 150 vertices and additional chords\n");
        printf("20. Maximum-size graph (200 vertices)\n");

        printf("\n 0. Exit\n");
        printf("\nYour choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("\nInvalid input. Please enter a number from 0 to 20.\n");
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) { }
            continue;
        }

        if (choice == 0) {
            break;
        }

        if (choice < 1 || choice > TEST_COUNT) {
            printf("\nInvalid test number. Please choose from 1 to 20.\n");
            continue;
        }

        printf("\n====================================\n");
        printf("             TEST %d\n", choice);
        printf("====================================\n");

        run_directed_test(choice, 1);
        run_undirected_test(choice, 1);

        printf("\nPress Enter to return to the menu...");
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) { }
        getchar();

    } while (1);

    printf("\nProgram finished.\n");
    return 0;
}
