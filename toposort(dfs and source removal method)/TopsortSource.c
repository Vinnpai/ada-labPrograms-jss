#include <stdio.h>
#include <stdlib.h>

// -------------------------- Globals --------------------------
int n;
int adjMat[100][100];
int indeg[100];
int opcount = 0;
int queue[100], front = -1, rear = -1;

// -------------------------- TOPOLOGICAL SORT USING BFS --------------------------
int bfs()
{
  

    // Enqueue all vertices with indegree 0
    for (int i = 0; i < n; i++)
    {
        if (indeg[i] == 0)
        {
            queue[++rear] = i;
        }
    }

    while (front != rear)
    {
        int curr = queue[++front];
        count++;

        for (int i = 0; i < n; i++)
        {
            opcount++; // count edge check
            if (adjMat[curr][i])
            {
                opcount++; // count indegree update
                indeg[i]--;
                if (indeg[i] == 0)
                {
                    queue[++rear] = i;
                }
            }
        }
    }

    return count != n;  // Return 1 if cycle exists
}

// -------------------------- TESTER FUNCTION --------------------------
void tester()
{
    printf("Enter number of vertices:\n");
    scanf("%d", &n);

    // Reset indegree
    for (int i = 0; i < n; i++)
        indeg[i] = 0;

    printf("Enter the adjacency matrix:\n");
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            scanf("%d", &adjMat[i][j]);
            if (adjMat[i][j])
                indeg[j]++;
        }
    }
   front=-1;
   rear=-1;
    opcount = 0;
    if (bfs())
    {
        printf("Cycle exists.. Cannot perform topological sorting!!!\n");
    }
    else
    {
        printf("Topological sorting order:\n");
        for (int i = 0; i <= rear; i++)
        {
            printf("%d ", queue[i]);
        }
        printf("\nTotal operations: %d\n", opcount);
    }
}

// -------------------------- PLOTTER FUNCTION --------------------------
void plotter()
{
    FILE *best = fopen("topo_best.txt", "w");
    FILE *worst = fopen("topo_worst.txt", "w");

    for (n = 1; n <= 20; n++)
    {
        // --------------------- BEST CASE (000...0 matrix) ---------------------
        for (int i = 0; i < n; i++)
        {
            indeg[i] = 0;
            for (int j = 0; j < n; j++)
                adjMat[i][j] = 0;
        }

        opcount = 0;
        bfs();
        fprintf(best, "%d\t%d\n", n, opcount);

        // --------------------- WORST CASE (i -> j for j > i) ---------------------
        for (int i = 0; i < n; i++)
        {
            indeg[i] = 0;
            for (int j = 0; j < n; j++)
                adjMat[i][j] = 0;
        }

        for (int i = 0; i < n; i++)
        {
            for (int j = i + 1; j < n; j++)
            {
                adjMat[i][j] = 1;
                indeg[j]++;
            }
        }

        opcount = 0;
        bfs();
        fprintf(worst, "%d\t%d\n", n, opcount);
    }

    fclose(best);
    fclose(worst);
    printf("Plot data written to topo_best.txt and topo_worst.txt\n");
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