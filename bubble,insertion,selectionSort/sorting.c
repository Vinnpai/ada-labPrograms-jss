#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int count;
int arr[100];
int n;

void bubblesort()
{

    int i, j, t, flag = 0;
    for (i = 0; i < n - 1; i++)
    {
        flag = 0;
        for (j = 0; j < n - i - 1; j++)
        {
            count++;
            if (arr[j] > arr[j + 1])
            {
                t = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = t;
                flag = 1;
            }
        }
        if (flag == 0)
            break;
    }
    
}

void insertionSort()
{
 
    for (int i = 1; i < n; i++)
    {
        int val = arr[i];
        int j = i - 1;
        while (j>=0 && arr[j] > val)
        {   count++;
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = val;
    }
}

void selectionSort()
{
  
    for (int i = 0; i < n - 1; i++)
    {
        int mini = i;
        for (int j = i+ 1; j < n; j++)
        {
            count++;
            if (arr[j] < arr[mini])
                mini = j;
        }
        if (min != i)
        {
            int temp = arr[mini];
            arr[mini] = arr[i];
            arr[i] = temp;
        }
    }
}

// ✅ Bubble Sort Plotter (10 to 100)
void plotter1()
{
    srand(time(NULL));
    FILE *f1, *f2, *f3;
    f1 = fopen("Bubblebest.txt", "w");
    f2 = fopen("Bubbleworst.txt", "w");
    f3 = fopen("Bubbleavg.txt", "w");

    for (n = 10; n <= 100; n += 10)
    {
        // Worst case
        for (int i = 0; i < n; i++)
            arr[i] = n - i;
        bubblesort();
        fprintf(f2, "%d\t%d\n", n, count);

        // Best case
        for (int i = 0; i < n; i++)
            arr[i] = i + 1;
        bubblesort();
        fprintf(f1, "%d\t%d\n", n, count);

        // Average case
        for (int i = 0; i < n; i++)
            arr[i] = rand() % n;
        bubblesort();
        fprintf(f3, "%d\t%d\n", n, count);
    }

    fclose(f1);
    fclose(f2);
    fclose(f3);
}

// ✅ Insertion Sort Plotter (10 to 100)
void plotter2()
{
    srand(time(NULL));
    FILE *f1, *f2, *f3;
    f1 = fopen("Insertionbest.txt", "w");
    f2 = fopen("Insertionworst.txt", "w");
    f3 = fopen("Insertionavg.txt", "w");

    for (n = 10; n <= 100; n += 10)
    {
        // Worst case
        for (int i = 0; i < n; i++)
            arr[i] = n - i;
            count=0;
        insertionSort();
        fprintf(f2, "%d\t%d\n", n, count);

        // Best case
        for (int i = 0; i < n; i++)
            arr[i] = i + 1;
            count=0;
        insertionSort();
        fprintf(f1, "%d\t%d\n", n, count);

        // Average case
        for (int i = 0; i < n; i++)
            arr[i] = rand() % n;
            count=0;
        insertionSort();
        fprintf(f3, "%d\t%d\n", n, count);
    }

    fclose(f1);
    fclose(f2);
    fclose(f3);
}

// ✅ Selection Sort Plotter (10 to 100)
void plotter3()
{
    FILE *f = fopen("selectionsort.txt", "w");

    for (n = 10; n <= 100; n += 10)
    {
        for (int i = 0; i < n; i++)
            arr[i] = rand() % n;

        selectionSort();
        fprintf(f, "%d\t%d\n", n, count);
    }

    fclose(f);
}

int main()
{
    int ch, f;
    printf("Enter \n1.Tester\n2.Plotter\n");
    scanf("%d", &f);
    if (f == 1)
    {
        printf("\nEnter array size: ");
        scanf("%d", &n);
        printf("Enter the array elements: ");
        for (int i = 0; i < n; i++)
            scanf("%d", &arr[i]);

        printf("\nEnter \n1. Bubble sort\n2. Insertion Sort\n3. Selection Sort\n");
        printf("Enter your choice: ");
        scanf("%d", &ch);
        switch (ch)
        {
        case 1:
            count=0;
            bubblesort();
            printf("\nArray after bubble sort:\n");
            for (int i = 0; i < n; i++) printf("%d ", arr[i]);
            break;
        case 2:
        count=0;
            insertionSort();
            printf("\nArray after insertion sort:\n");
            for (int i = 0; i < n; i++) printf("%d ", arr[i]);
            break;
        case 3:
        count=0;
            selectionSort();
            printf("\nArray after selection sort:\n");
            for (int i = 0; i < n; i++) printf("%d ", arr[i]);
            break;
        default:
            printf("Invalid choice! ");
        }
        printf("\n");
    }
    else if (f == 2)
    {
        printf("\nEnter \n1. Bubble sort\n2. Insertion Sort\n3. Selection Sort\n");
        printf("Enter your choice: ");
        scanf("%d", &ch);
        switch (ch)
        {
        case 1:
            plotter1();
            break;
        case 2:
            plotter2();
            break;
        case 3:
            plotter3();
            break;
        default:
            printf("Invalid choice.\n");
        }
    }
    else
    {
        printf("Invalid choice.\n");
    }
}