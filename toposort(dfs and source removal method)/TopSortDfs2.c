#include <stdio.h>
#include <stdlib.h>

int visited[20];
int stack[20];
int top = -1;
int opcount = 0;

// -------------------- DFS FUNCTION --------------------
void dfs(int v, int n, int adjMat[n][n]) {
    visited[v] = 1;
    for (int i = 0; i < n; i++) {
       opcount++;
        if (adjMat[v][i] && !visited[i])
        {
            opcount++;
            dfs(i, n, adjMat);
        }
    }
    stack[++top] = v;
}

// -------------------- PLOTTER FUNCTION --------------------
void plotter() {
    FILE *fp1 = fopen("dfs_worst.txt", "w");  // Worst case
    FILE *fp2 = fopen("dfs_best.txt", "w");   // Best case

    for (int n = 1; n <= 10; n++) {
        int adjMat[n][n];

        // ========== WORST CASE ==========
        // Upper triangle DAG (complete)
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                adjMat[i][j] = (i < j) ? 1 : 0;

        for (int i = 0; i < n; i++)
            visited[i] = 0;

        top = -1;
        opcount = 0;

        for (int i = 0; i < n; i++)
            if (!visited[i])
                dfs(i, n, adjMat);

        fprintf(fp1, "%d\t%d\n", n, opcount);

        // ========== BEST CASE ==========
        // No edges at all
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                adjMat[i][j] = 0;

        for (int i = 0; i < n; i++)
            visited[i] = 0;

        top = -1;
        opcount = 0;

        for (int i = 0; i < n; i++)
            if (!visited[i])
                dfs(i, n, adjMat);

        fprintf(fp2, "%d\t%d\n", n, opcount);
    }

    fclose(fp1);
    fclose(fp2);

    printf("Plot data written to dfs_worst.txt and dfs_best.txt\n");
}

// -------------------- MAIN FUNCTION --------------------
int main() {
    int choice;
    printf("Enter:\n1. Plot DFS Topological Sort (Best & Worst)\nChoice: ");
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            plotter();
            break;
        default:
            printf("Invalid choice.\n");
    }

    return 0;
}