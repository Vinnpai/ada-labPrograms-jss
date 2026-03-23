/* program to implement quick sort*/
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int count;

void swap(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

// partition function with optional middle-element pivot for best case
int partition(int *arr, int beg, int end, int useMiddlePivot)
{
    if (useMiddlePivot) {
        int mid = (beg + end) / 2;
        swap(&arr[beg], &arr[mid]);  // move middle element to start
    }

    int pivot = arr[beg];
    int i = beg;
    int j = end + 1;

    do
    {
        do {
            i++;
            count++;
        } while (i <= end && arr[i] <= pivot);

        do {
            j--;
            count++;
        } while (arr[j] > pivot);

        if (i < j)
            swap(&arr[i], &arr[j]);

    } while (i < j);

    swap(&arr[beg], &arr[j]);
    return j;
}

// quicksort with middle-pivot option
void quicksort(int *arr, int beg, int end, int useMiddlePivot)
{
    if (beg < end)
    {
        int split = partition(arr, beg, end, useMiddlePivot);
        quicksort(arr, beg, split - 1, useMiddlePivot);
        quicksort(arr, split + 1, end, useMiddlePivot);
    }
}

void tester()
{
    int n;
    printf("ENTER THE NUMBER OF ELEMENTS\n");
    scanf("%d", &n);
    int arr[n];

    printf("ENTER THE ELEMENTS OF THE ARRAY\n");
    for (int i = 0; i < n; i++)
        scanf("%d", &arr[i]);

    printf("THE ELEMENTS OF THE ARRAY BEFORE SORTING\n");
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");

    quicksort(arr, 0, n - 1, 0);  // normal quicksort
    printf("THE ELEMENTS OF THE ARRAY AFTER SORTING\n");
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n\n");
}

void plotter()
{
    srand(time(NULL));
    FILE *f1 = fopen("Quickbest.txt", "w");
    FILE *f2 = fopen("Quickworst.txt", "w");
    FILE *f3 = fopen("Quickavg.txt", "w");

    for (int n = 10; n <= 100; n += 10)
    {
        int arr[n];

        // Best case
        for (int i = 0; i < n; i++)
            arr[i] = i + 1;  // sorted array
        count = 0;
        quicksort(arr, 0, n - 1, 1);  // use middle-element pivot
        fprintf(f1, "%d\t%d\n", n, count);

        // Worst case
        for (int i = 0; i < n; i++)
            arr[i] = i + 1;  // sorted array, first-element pivot
        count = 0;
        quicksort(arr, 0, n - 1, 0);  
        fprintf(f2, "%d\t%d\n", n, count);

        // Average case
        for (int i = 0; i < n; i++)
            arr[i] = rand() % n;
        count = 0;
        quicksort(arr, 0, n - 1, 0);
        fprintf(f3, "%d\t%d\n", n, count);
    }

    fclose(f1);
    fclose(f2);
    fclose(f3);
}

int main()
{
    int ch;
    printf("Enter your choice: \n\n1.Tester\n2.Plotter\n\n");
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
        printf("Invalid choice!!!\n\n");
    }
}