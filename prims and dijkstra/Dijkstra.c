#include <stdio.h>
#include <limits.h>

int adj[100][100], dist[100], visited[100], opcount;
int n;

// ------------------------ DIJKSTRA'S FUNCTION ------------------------
void dijkstra(int start)
{
    // Initialize distances and visited array
    for (int i = 0; i < n; i++)
    {
        dist[i] = INT_MAX;
        visited[i] = 0;
    }

    dist[start] = 0; // distance to start vertex is 0

    for (int count = 1; count < n; count++)
    {
        int min = INT_MAX, u = -1;

        // Find the unvisited vertex with the smallest distance
        for (int i = 0; i < n; i++)
        {
            opcount++;
            if (!visited[i] && dist[i] < min)
            {
                min = dist[i];
                u = i;
            }
        }

        if (u == -1)
            break;               // no more reachable vertices
        else
            visited[u] = 1;      // mark the chosen vertex as visited

        // Update distances of neighbors
        for (int i = 0; i < n; i++)
        {
            opcount++;
            if (!visited[i] && adj[u][i] != INT_MAX && dist[u] + adj[u][i] < dist[i])
            {
                dist[i] = dist[u] + adj[u][i];
            }
        }
    }
}

// ------------------------ TESTER FUNCTION ------------------------
void tester()
{
    printf("Enter number of vertices: ");
    scanf("%d", &n);

    printf("Enter adjacency matrix (0 if no edge):\n");
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            scanf("%d", &adj[i][j]);

            if (i == j)
                adj[i][j] = INT_MAX;   // no self-loops
            else if (adj[i][j] == 0)
                adj[i][j] = INT_MAX;   // no edge
        }
    }

    int start;
    printf("Enter starting vertex (0-based index): ");
    scanf("%d", &start);

    opcount = 0;
    dijkstra(start);

    // Print results here
    printf("Vertex\tDistance from source %d\n", start);
    for (int i = 0; i < n; i++)
    {
        if (dist[i] == INT_MAX)
            printf("%d\tINF\n", i);
        else
            printf("%d\t%d\n", i, dist[i]);
    }

    printf("Operations counted = %d\n", opcount);
}

// ------------------------ PLOTTER FUNCTION ------------------------
void plotter()
{
    FILE *f = fopen("dijkstra_plot.txt", "w");

    for (n = 1; n <= 100; n += 10)
    {
        // Build a simple complete graph with weights = (i+j)%10+1
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < n; j++)
            {
                if (i == j)
                    adj[i][j] = INT_MAX;
                else
                    adj[i][j] = (i + j) % 10 + 1;
            }
        }

        opcount = 0;
        dijkstra(0); // start from vertex 0
        fprintf(f, "%d\t%d\n", n, opcount);
    }

    fclose(f);
    printf("Plot data written to dijkstra_plot.txt\n");
}

// ------------------------ MAIN FUNCTION ------------------------
int main()
{
    int choice;
    printf("Enter\n1. Tester\n2. Plotter\n");
    scanf("%d", &choice);

    switch (choice)
    {
        case 1: tester(); break;
        case 2: plotter(); break;
        default: printf("Invalid choice\n");
    }
    return 0;
}