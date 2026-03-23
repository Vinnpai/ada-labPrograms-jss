#include <stdio.h>
#include <stdlib.h>

int n, adjMat[100][100], visited[100], opcount, components, isCycle;

// ------------------------ BFS FUNCTION ------------------------
void bfs(int start)
{
    int queue[100], front = -1, rear = -1, parent[100];
    queue[++rear] = start;
    visited[start] = 1;
    parent[start] = -1;

    printf("%d ", start); // print as soon as discovered

    while (front < rear)
    {
        int v = queue[++front];
        for (int i = 0; i < n; i++)
        {
            opcount++;
            if (adjMat[v][i] && !visited[i])
            {
                visited[i] = 1;
                parent[i] = v;
                queue[++rear] = i;
                printf("%d ", i); // print here itself
            }
            else if (adjMat[v][i] == 1 && visited[i] == 1 && parent[v] != i)
            {
                isCycle = 1;
            }
        }
    }
}

// ------------------------ TESTER FUNCTION ------------------------
void tester()
{
    printf("Enter number of vertices:\n");
    scanf("%d", &n);

    printf("Enter adjacency matrix:\n");
    for (int i = 0; i < n; i++)
    {
        visited[i] = 0;
        for (int j = 0; j < n; j++)
            scanf("%d", &adjMat[i][j]);
    }

    opcount = 0;
    components = 0;
    isCycle = 0;

    for (int i = 0; i < n; i++)
    {
        if (!visited[i])
        {
            components++;
            printf("Component %d: ", components);
            bfs(i);
            printf("\n");
        }
    }

    printf("\nTotal Components: %d\n", components);
    printf("Graph is %sconnected\n", components == 1 ? "" : "not ");
    printf("Graph is %sacyclic\n", isCycle ? "not " : "");
    printf("Total operations: %d\n", opcount);
}

// ------------------------ PLOTTER FUNCTION ------------------------
void plotter()
{
    FILE *best = fopen("bfs_best.txt", "w");
    FILE *worst = fopen("bfs_worst.txt", "w");

    for (n = 1; n <= 20; n++)
    {
        // ---------- BEST CASE: Tree (no cycle, connected) ----------
        for (int i = 0; i < n; i++)
        {
            visited[i] = 0;
            for (int j = 0; j < n; j++)
                adjMat[i][j] = 0;
        }

        for (int i = 0; i < n - 1; i++)
        {
            adjMat[i][i + 1] = 1;
            adjMat[i + 1][i] = 1;
        }

        opcount = 0;
        isCycle = 0;
        bfs(0);
        fprintf(best, "%d\t%d\n", n, opcount);

        // ---------- WORST CASE: Complete Graph ----------
        for (int i = 0; i < n; i++)
        {
            visited[i] = 0;
            for (int j = 0; j < n; j++)
                adjMat[i][j] = (i == j ? 0 : 1);
        }

        opcount = 0;
        isCycle = 0;
        for (int i = 0; i < n; i++)
        {
            if (!visited[i])
                bfs(i);
        }
        fprintf(worst, "%d\t%d\n", n, opcount);
    }

    fclose(best);
    fclose(worst);
    printf("Plot data written to bfs_best.txt and bfs_worst.txt\n");
}

// ------------------------ MAIN FUNCTION ------------------------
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