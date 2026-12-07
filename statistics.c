#include <stdio.h>
#include <stdlib.h>

void sort(int a[], int n) {
    for (int i = 1; i < n; i++) {
        int x = a[i], j = i - 1;
        while (j >= 0 && a[j] > x) {
            a[j + 1] = a[j]; j--;
        }
        a[j + 1] = x;
    }
}
double mean(const int a[], int n) {
    double sum = 0;
    for (int i = 0; i < n; i++) sum += a[i];
    return sum / n;
}
double median(const int a[], int n) {
    return n % 2 ? a[n/2] : ((double)a[n/2-1] + a[n/2])/2;
}
void mode(const int a[], int n) {
    int best = 0;
    for (int pass = 0; pass < 2; pass++) {
        for (int i = 0; i < n;) {
            int j = i + 1;
            while (j < n && a[j] == a[i]) j++;
            if (!pass && j-i > best) best = j-i;
            if (pass && j-i == best && best > 1) printf(" %d", a[i]);
            i = j;
        }
    }
    if (best == 1) printf(" none");
    puts("");
}
int main(void) {
    int n;
    printf("Enter count: ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > 100000) return 1;
    int *a = malloc((size_t)n * sizeof *a);
    if (!a) return 1;
    printf("Enter integers: ");
    for (int i = 0; i < n; i++) {
        if (scanf("%d", &a[i]) != 1) { free(a); return 1; }
    }
    sort(a, n);
    printf("Mean: %.2f\nMedian: %.2f\nMode:", mean(a,n), median(a,n));
    mode(a, n);
    free(a);
    return 0;
}
