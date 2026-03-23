#include <stdio.h>
#include <stdlib.h>

int n, adjMat[100][100], visited[100], opcount, components, isCycle;

// ------------------------ DFS FUNCTION ------------------------
void dfs(int v, int parent)
{
    opcount++;
    visited[v] = 1;
for(int i=0;i<n;i++)
{
    opcount++;
    if (adjMat[v][i] && !visited[i]) {
       opcount++;
        dfs(i, v);
    } 
    if (adjMat[v][i]==1 && visited[i]==1 && i != parent)
     {
        isCycle = 1;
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
            dfs(i, -1);
            for (int j = 0; j < n; j++)
                if (visited[j])
                    printf("%d ", j);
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
    FILE *best = fopen("dfs_best.txt", "w");
    FILE *worst = fopen("dfs_worst.txt", "w");

    for (n = 1; n <= 20; n++)
    {
        // ---------- BEST CASE: Tree (no cycle, connected) ----------
        for (int i = 0; i < n; i++)
        {
            visited[i] = 0;
            for (int j = 0; j < n; j++)
                adjMat[i][j] = 0;
        }

   
        opcount = 0;
        isCycle = 0;
        dfs(0, -1);
        fprintf(best, "%d\t%d\n", n, opcount);

        // ---------- WORST CASE: Complete Graph ----------
        for (int i = 0; i < n; i++)
        {
            visited[i] = 0;
            for (int j = 0; j < n; j++)
               if(i==j)
               {
                adjMat[i][j]=0;
               }
               else{
                adjMat[i][j]=1;
               }
        }

        opcount = 0;
        isCycle = 0;
        for (int i = 0; i < n; i++) {
            if (!visited[i]) {
                dfs(i, -1);
            }
        }
        fprintf(worst, "%d\t%d\n", n, n*(n-1));
    }

    fclose(best);
    fclose(worst);
    printf("Plot data written to dfs_best.txt and dfs_worst.txt\n");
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