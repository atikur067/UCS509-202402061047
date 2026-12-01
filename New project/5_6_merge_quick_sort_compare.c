/* Merge sort vs Quick sort: implementation + comparison
   (comparisons, element moves, and running time) */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

long mCmp, mMov, qCmp, qMov;

/* ---------------- Merge Sort ---------------- */
void merge(int a[], int l, int m, int r) {
    int n1 = m - l + 1, n2 = r - m;
    int *L = malloc(n1 * sizeof(int)), *R = malloc(n2 * sizeof(int));
    for (int i = 0; i < n1; i++) L[i] = a[l + i];
    for (int j = 0; j < n2; j++) R[j] = a[m + 1 + j];
    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2) {
        mCmp++; mMov++;
        if (L[i] <= R[j]) a[k++] = L[i++]; else a[k++] = R[j++];
    }
    while (i < n1) { a[k++] = L[i++]; mMov++; }
    while (j < n2) { a[k++] = R[j++]; mMov++; }
    free(L); free(R);
}

void mergeSort(int a[], int l, int r) {
    if (l >= r) return;
    int m = l + (r - l) / 2;
    mergeSort(a, l, m);
    mergeSort(a, m + 1, r);
    merge(a, l, m, r);
}

/* ---------------- Quick Sort (Lomuto, random pivot) ---------------- */
void swap(int *x, int *y) { int t = *x; *x = *y; *y = t; qMov += 3; }

int partition(int a[], int lo, int hi) {
    int p = lo + rand() % (hi - lo + 1);   /* random pivot avoids worst case on sorted input */
    swap(&a[p], &a[hi]);
    int pivot = a[hi], i = lo - 1;
    for (int j = lo; j < hi; j++) {
        qCmp++;
        if (a[j] <= pivot) swap(&a[++i], &a[j]);
    }
    swap(&a[i + 1], &a[hi]);
    return i + 1;
}

void quickSort(int a[], int lo, int hi) {
    if (lo < hi) {
        int p = partition(a, lo, hi);
        quickSort(a, lo, p - 1);
        quickSort(a, p + 1, hi);
    }
}

/* ---------------- helpers ---------------- */
int isSorted(int a[], int n) {
    for (int i = 1; i < n; i++) if (a[i - 1] > a[i]) return 0;
    return 1;
}

void run(const char *label, int *orig, int n) {
    int *a = malloc(n * sizeof(int)), *b = malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) a[i] = b[i] = orig[i];
    mCmp = mMov = qCmp = qMov = 0;

    clock_t t = clock();
    mergeSort(a, 0, n - 1);
    double tm = (double)(clock() - t) / CLOCKS_PER_SEC * 1000;

    t = clock();
    quickSort(b, 0, n - 1);
    double tq = (double)(clock() - t) / CLOCKS_PER_SEC * 1000;

    printf("\n%s (n = %d)\n", label, n);
    printf("%-12s %12s %12s %12s %8s\n", "Algorithm", "Comparisons", "Moves", "Time(ms)", "Sorted");
    printf("%-12s %12ld %12ld %12.3f %8s\n", "Merge sort", mCmp, mMov, tm, isSorted(a, n) ? "yes" : "NO");
    printf("%-12s %12ld %12ld %12.3f %8s\n", "Quick sort", qCmp, qMov, tq, isSorted(b, n) ? "yes" : "NO");
    free(a); free(b);
}

int main(void) {
    int n;
    printf("Enter array size (e.g. 100000): ");
    if (scanf("%d", &n) != 1 || n <= 0) return 1;
    srand((unsigned)time(NULL));
    int *d = malloc(n * sizeof(int));

    for (int i = 0; i < n; i++) d[i] = rand();
    run("Random data", d, n);

    for (int i = 0; i < n; i++) d[i] = i;
    run("Already sorted data", d, n);

    for (int i = 0; i < n; i++) d[i] = n - i;
    run("Reverse sorted data", d, n);

    free(d);
    return 0;
}
