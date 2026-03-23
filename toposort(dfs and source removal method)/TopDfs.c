#include <stdio.h>
#include <stdlib.h>

// -------------------------- Globals --------------------------
int n;                    // number of vertices
int adjMat[20][20];       // adjacency matrix
int stack[20];            // stack for topo order
int top = -1;             // stack pointer
int visited[20];          // visited array
int opcount = 0;          // operation counter

// -------------------------- DFS FUNCTION --------------------------
void dfs(int v)
{
    visited[v] = 1;
    opcount++;

    for (int i = 0; i < n; i++)
    {
        if (adjMat[v][i] && !visited[i])
            dfs(i);
    }

    stack[++top] = v; // push to stack after visiting
}

// -------------------------- TESTER FUNCTION --------------------------
void tester()
{
    printf("Enter number of vertices:\n");
    scanf("%d", &n);

    printf("Enter the adjacency matrix:\n");
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            scanf("%d", &adjMat[i][j]);

    // Reset visited and stack
    for (int i = 0; i < n; i++)
        visited[i] = 0;
    top = -1;
    opcount = 0;

    // Call DFS
    for (int i = 0; i < n; i++)
        if (!visited[i])
            dfs(i);

    printf("Topological sorting order (DFS):\n");
    for (int i = top; i >= 0; i--)
        printf("%d ", stack[i]);
    printf("\nTotal operations: %d\n", opcount);
}

// -------------------------- PLOTTER FUNCTION --------------------------
void plotter()
{
    FILE *f1 = fopen("srcrmMatTopSortDFS.txt", "w");

    for (n = 1; n <= 10; n++)
    {
        // Create upper triangle DAG
        for (int i = 0; i < n; i++)
        {
            visited[i] = 0;
            for (int j = 0; j < n; j++)
                adjMat[i][j] = 0;
        }

        for (int i = 0; i < n; i++)
            for (int j = i + 1; j < n; j++)
                adjMat[i][j] = 1;

        top = -1;
        opcount = 0;

        for (int i = 0; i < n; i++)
            if (!visited[i])
                dfs(i);

        fprintf(f1, "%d\t%d\n", n, opcount);
    }

    fclose(f1);
    printf("Plot data written to srcrmMatTopSortDFS.txt\n");
}

// -------------------------- MAIN FUNCTION --------------------------
int main()
{
    int choice;
    printf("Enter\n1. Tester\n2. Plotter\n");
    scanf("%d", &choice);

    switch (choice)
    {
    case 1:
        tester();
        break;
    case 2:
        plotter();
        break;
    default:
        printf("Invalid choice\n");
    }
    return 0;
}