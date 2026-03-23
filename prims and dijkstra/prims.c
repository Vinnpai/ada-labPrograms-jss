#include <stdio.h>
#include <limits.h>

int adj[100][100], visited[100], opcount, totalCost;
int n;

int istester=0;

// ------------------------ PRIM'S FUNCTION ------------------------
void prims()
{
    int edges = 0;
    totalCost = 0;

    // Start from vertex 0
    visited[0] = 1;

    while (edges < n - 1)
    {
        int min = INT_MAX;
        int u = -1, v = -1;

        // Find the minimum edge connecting visited to unvisited
        for (int i = 0; i < n; i++)
        {
            if (visited[i])
            {
                for (int j = 0; j < n; j++)
                {
                    opcount++;
                    if (!visited[j] && adj[i][j] < min)
                    {
                        min = adj[i][j];
                        u = i;
                        v = j;
                    }
                }
            }
        }

        if (u != -1 && v != -1)
        {
            if(istester)
            {
            printf("%d -- %d (weight %d)\n", u, v, adj[u][v]);
            }
            totalCost += adj[u][v];
            visited[v] = 1;
            edges++;
        }
    }
}

// ------------------------ TESTER FUNCTION ------------------------
void tester()
{
    istester=1;
    printf("Enter number of vertices: ");
    scanf("%d", &n);

    printf("Enter adjacency matrix (0 if no edge):\n");
    for (int i = 0; i < n; i++)
    {
        visited[i] = 0;
        for (int j = 0; j < n; j++)
        {
            scanf("%d", &adj[i][j]);
            if (i == j) adj[i][j] = INT_MAX;   // no self-loops
            if (adj[i][j] == 0) adj[i][j] = INT_MAX; // treat 0 as no edge
        }
    }

    opcount = 0;
    printf("\nMST edges are:\n");
    prims();

    printf("Total cost of MST = %d\n", totalCost);
    printf("Operations counted = %d\n", opcount);
}

// ------------------------ PLOTTER FUNCTION ------------------------
void plotter()
{
    FILE *f = fopen("prims_plot.txt", "w");
    

    for (n = 10; n <= 100; n += 10)
    {
        // Build a simple complete graph with weights = (i+j)%10+1
        for (int i = 0; i < n; i++)
        {
            visited[i] = 0;
            for (int j = 0; j < n; j++)
            {
                if (i == j)
                    adj[i][j] = INT_MAX;
                else
                    adj[i][j] = (i + j) % 10 + 1;
            }
        }

        opcount = 0;
        prims();
        fprintf(f, "%d\t%d\n", n, opcount);
    }

    fclose(f);
    printf("Plot data written to prims_plot.txt\n");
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