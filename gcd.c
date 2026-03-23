#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

int count = 0;

// Euclid's Algorithm
int gcdEuclid(int m, int n)
{
    while (n != 0)
    {
        count++;
        int temp = m % n;
        m = n;
        n = temp;
    }
    return m;
}

// Consecutive Integer Checking
int gcdConsecutiveIntegerCheck(int m, int n)
{
    int t = m > n ? n : m;
    for (int i = t; i > 0; i--)
    {
        count++;
        if (m % i == 0 && n % i == 0)
            return i;
    }
    return 1; // keep for safety
}

// Repeated Subtraction (Modified Euclid)
int modifiedEuclids(int m, int n)
{
    if (n == 0 || m == 0)
        return m > n ? m : n;

    while (m != n)
    {
        count++;
        if (m > n)
            m -= n;
        else
            n -= m;
    }
    return n;
}

// Tester Mode
void tester()
{
    int m, n;
    printf("Enter 2 numbers: ");
    scanf("%d%d", &m, &n);

    count = 0;
    printf("GCD through Euclid's Algorithm: %d\n", gcdEuclid(m, n));

    count = 0;
    printf("GCD through Consecutive Checking: %d\n", gcdConsecutiveIntegerCheck(m, n));

    count = 0;
    printf("GCD through Repeated Subtraction: %d\n", modifiedEuclids(m, n));
}

// Plotter Mode
void plotter()
{
    FILE *f1 = fopen("euclidBest.txt", "w");
    FILE *f2 = fopen("euclidWorst.txt", "w");
    FILE *f3 = fopen("consecBest.txt", "w");
    FILE *f4 = fopen("consecWorst.txt", "w");
    FILE *f5 = fopen("modifiedBest.txt", "w");
    FILE *f6 = fopen("modifiedWorst.txt", "w");

    for (int iter = 10; iter <= 100; iter += 10)
    {
        int min, max;

        // Euclid
        min = INT_MAX;
        max = INT_MIN;
        for (int i = 2; i <= iter; i++)
        {
            for (int j = 2; j <= iter; j++)
            {
                count = 0;
                gcdEuclid(i, j);
                if (count < min) min = count;
                if (count > max) max = count;
            }
        }
        fprintf(f1, "%d\t%d\n", iter, min);
        fprintf(f2, "%d\t%d\n", iter, max);

        // Consecutive Integer Checking
        min = INT_MAX;
        max = INT_MIN;
        for (int i = 2; i <= iter; i++)
        {
            for (int j = 2; j <= iter; j++)
            {
                count = 0;
                gcdConsecutiveIntegerCheck(i, j);
                if (count < min) min = count;
                if (count > max) max = count;
            }
        }
        fprintf(f3, "%d\t%d\n", iter, min);
        fprintf(f4, "%d\t%d\n", iter, max);

        // Modified Euclid
        min = INT_MAX;
        max = INT_MIN;
        for (int i = 2; i <= iter; i++)
        {
            for (int j = 2; j <= iter; j++)
            {
                count = 0;
                modifiedEuclids(i, j);
                if (count < min) min = count;
                if (count > max) max = count;
            }
        }
        fprintf(f5, "%d\t%d\n", iter, min);
        fprintf(f6, "%d\t%d\n", iter, max);
    }

    fclose(f1);
    fclose(f2);
    fclose(f3);
    fclose(f4);
    fclose(f5);
    fclose(f6);
}

// Main Menu
int main()
{
    int ch;
    printf("Enter:\n1. Tester\n2. Plotter\nChoice: ");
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
        printf("Invalid Choice!\n");
    }

    return 0;
}