#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int n;
int dist[100][100];
int adjMat[100][100];
int opcount = 0;

// -------------------- Floyd-Warshall using globals --------------------
void floyds() {
    opcount = 0;

    // Initialize distance matrix from adjMat, treating 9999 as INF
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            dist[i][j] = adjMat[i][j];

    // Main Floyd-Warshall loop
    for (int k = 0; k < n; k++)
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++) {
                opcount++;
                if (dist[i][k] != 9999 && dist[k][j] != 9999 &&
                    dist[i][k] + dist[k][j] < dist[i][j]) {
                    dist[i][j] = dist[i][k] + dist[k][j];
                }
            }
}

// -------------------- Tester --------------------
void tester() {
    printf("Enter number of nodes: ");
    scanf("%d", &n);

    printf("Enter adjacency matrix (9999 for INF):\n");
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            scanf("%d", &adjMat[i][j]);

    floyds();

    printf("\nShortest distance matrix:\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++)
            printf("%d\t", dist[i][j]);
        printf("\n");
    }

    printf("\nTotal comparisons: %d\n", opcount);
}

// -------------------- Plotter --------------------
void plotter() {
    srand(time(NULL));
    FILE *fp = fopen("floydes.txt", "w");

    for (n = 10; n <=100; n+=10) {
       

        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                adjMat[i][j] = 0;
        opcount=0;
        floyds();
        fprintf(fp, "%d\t%d\n", n, opcount);
    }

    fclose(fp);
    printf("File generated: floydes.txt\n");
}

// -------------------- Main --------------------
int main() {
    int ch;
    printf("1. Tester\n2. Plotter\nEnter your choice: ");
    scanf("%d", &ch);

    if (ch == 1)
        tester();
    else if (ch == 2)
        plotter();
    else
        printf("Invalid choice.\n");

    return 0;
}