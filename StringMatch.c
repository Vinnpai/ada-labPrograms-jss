#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int count;

// Naive string matching (handwritten pseudocode logic)
int stringmatching(char *text, char *pattern, int n, int m)
{
   
    for (int i = 0; i <= n - m; i++)
    {
        int j = 0;
        while (j < m && pattern[j] == text[i + j])
        {
            count++;
            j++;
        }
        if (j == m)
            return i; // Match found at index i
    }
    return -1; // No match found
}

void tester()
{
    char text[100], pattern[100];

    printf("Enter the pattern: ");
    scanf("%s", pattern);
    printf("Enter the text: ");
    scanf("%s", text);

    int m = strlen(pattern);
    int n = strlen(text);

    int result = stringmatching(text, pattern, n, m);

    if (result != -1)
        printf("\nPattern '%s' matched at index %d in Text '%s'\n", pattern, result, text);
    else
        printf("\nPattern '%s' doesn't match in the Text '%s'\n", pattern, text);
}

void plotter()
{
    FILE *f1 = fopen("strbest.txt", "w");
    FILE *f2 = fopen("strworst.txt", "w");
    FILE *f3 = fopen("stravg.txt", "w");

    char text[1000], pattern[1000];

    // Fill text with all 'a'
    for (int i = 0; i < 1000; i++)
        text[i] = 'a';
        text[1000] = '\0'; 

    for (int m = 10; m <= 1000; m += 10)
    {
        // --- BEST CASE ---
        for (int i = 0; i < m; i++)
            pattern[i] = 'a';   // all 'a's
        pattern[m] = '\0';
        count=0;
        stringmatching(text, pattern, 1000, m);
        fprintf(f1, "%d\t%d\n", m, count);

        // --- WORST CASE ---
        for (int i = 0; i < m - 1; i++)
            pattern[i] = 'a';
        pattern[m - 1] = 'b';   // last char different
        pattern[m] = '\0';
        count=0;
        stringmatching(text, pattern, 1000, m);
        fprintf(f2, "%d\t%d\n", m, count);

        // --- AVERAGE CASE ---
        for (int i = 0; i < m; i++)
            pattern[i] = 'a' + rand() % 3;  // random 'a', 'b', 'c'
        pattern[m] = '\0';
        count=0;
        stringmatching(text, pattern, 1000, m);
        fprintf(f3, "%d\t%d\n", m, count);
    }

    fclose(f1);
    fclose(f2);
    fclose(f3);

    printf("Plot data saved to:\n - strbest.txt\n - strworst.txt\n - stravg.txt\n");
}

int main()
{
    int ch;
    printf("Enter\n1. Tester\n2. Plotter\n");
    scanf("%d", &ch);

    switch (ch)
    {
    case 1:
        tester();
        break;
    case 2:
        plotter();
        break;
    default:
        printf("Invalid choice.\n");
    }

    return 0;
}