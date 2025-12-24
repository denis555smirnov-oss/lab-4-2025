#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
void testSort(void (*SortFunc)(int*, int), int *arr, int n, const char* name) {
    int *copy = malloc(n * sizeof(int));
    memcpy(copy, arr, n * sizeof(int)); 
    clock_t start = clock();
    SortFunc(copy, n);
    clock_t end = clock();

    double time_spent = (double)(end - start) / CLOCKS_PER_SEC;
    printf("%s Время: %d %f сек.\n", name, n, time_spent);

    free(copy);
}
void merge(int *arr, int l, int m, int r) {
    int n1 = m - l + 1;
    int n2 = r - m;
    int *L = malloc(n1 * sizeof(int));
    int *R = malloc(n2 * sizeof(int));

    for (int i = 0; i < n1; i++) L[i] = arr[l + i];
    for (int j = 0; j < n2; j++) R[j] = arr[m + 1 + j];

    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) arr[k++] = L[i++];
        else arr[k++] = R[j++];
    }
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];

    free(L); free(R);
}

void mergeSort(int *arr, int l, int r) {
    if (l < r) {
        int m = l + (r - l) / 2;
        mergeSort(arr, l, m);
        mergeSort(arr, m + 1, r);
        merge(arr, l, m, r);
    }
}

void mergeSortWrapper(int *arr, int n) {
    mergeSort(arr, 0, n - 1);
}
void bubbleSort(int *arr, int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}


void insertionSort(int *arr, int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j = j - 1;
        }
        arr[j + 1] = key;
    }
}
int main() {
    int sizes[] = {10, 1000, 10000, 100000};
    srand(time(NULL));

    for (int i = 0; i < 4; i++) {
        int n = sizes[i];
        int *arr = malloc(n * sizeof(int));
        for (int j = 0; j < n; j++) arr[j] = rand() % 100000;

        printf("--- Тест для размера %d ---\n", n);
        testSort(bubbleSort, arr, n, "Bubble Sort   ");
        testSort(insertionSort, arr, n, "Insertion Sort");
        testSort(mergeSortWrapper, arr, n, "Merge Sort    ");
        printf("\n");

        free(arr);
    }
    return 0;
}

