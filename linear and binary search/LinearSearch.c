#include <stdio.h>
#include <stdlib.h>

int count = 0;

// ✅ Tester with inline search logic
void tester()
{
    int n, key;
    printf("Enter number of elements: ");
    scanf("%d", &n);

    int arr[n];
    printf("Enter %d elements:\n", n);
    for (int i = 0; i < n; i++)
        scanf("%d", &arr[i]);

    printf("Enter the key to search: ");
    scanf("%d", &key);

    // 🔽 Inline Sequential Search
    count = 0;
    int index = -1;
    for (int i = 0; i < n; i++)
    {
        count++;
        if (arr[i] == key)
        {
            index = i;
            break;
        }
    }

    if (index != -1)
        printf("✅ Key found at index %d (comparisons = %d)\n", index, count);
    else
        printf("❌ Key not found (comparisons = %d)\n", count);
}

// ✅ Plotter with inline search logic
void plotter()
{
    FILE *f1 = fopen("seqBest.txt", "w");
    FILE *f2 = fopen("seqAvg.txt", "w");
    FILE *f3 = fopen("seqWorst.txt", "w");

    for (int size = 10; size <= 100; size += 10)
    {
        int arr[size];
        for (int i = 0; i < size; i++)
            arr[i] = i + 1;

        // Best Case (key at beginning)
        count = 0;
        for (int i = 0; i < size; i++)
        {
            count++;
            if (arr[i] == arr[0])
                break;
        }
        fprintf(f1, "%d\t%d\n", size, count);

        // Average Case (key in middle)
        count = 0;
        for (int i = 0; i < size; i++)
        {
            count++;
            if (arr[i] == arr[size / 2])
                break;
        }
        fprintf(f2, "%d\t%d\n", size, count);

        // Worst Case (key not present)
        count = 0;
        for (int i = 0; i < size; i++)
        {
            count++;
            if (arr[i] == -1) // Never true
                break;
        }
        fprintf(f3, "%d\t%d\n", size, count);
    }

    fclose(f1);
    fclose(f2);
    fclose(f3);

    printf("✅ Data written to seqBest.txt, seqAvg.txt, seqWorst.txt\n");
}

// ✅ Main with switch
int main()
{
    int choice;
    printf("Enter:\n1. Plotter\n2. Tester\nChoice: ");
    scanf("%d", &choice);

    switch (choice)
    {
        case 1:
            plotter();
            break;
        case 2:
            tester();
            break;
        default:
            printf("Invalid choice\n");
    }

    return 0;
}