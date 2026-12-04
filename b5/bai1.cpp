#include <stdio.h>
#include <stdlib.h>

int docFileVaIn(const char *tenFile, int **a, int *n, int **b, int *m) {
    FILE *f = fopen(tenFile, "r");
    if (f == NULL) {
        perror("Khong the mo file");
        return 0;
    }

    if (fscanf(f, "%d %d", n, m) != 2 || *n < 0 || *m < 0) {
        fprintf(stderr, "Du lieu n, m trong file khong hop le.\n");
        fclose(f);
        return 0;
    }

    *a = *n > 0 ? malloc((size_t)*n * sizeof(**a)) : NULL;
    *b = *m > 0 ? malloc((size_t)*m * sizeof(**b)) : NULL;

    if ((*n > 0 && *a == NULL) || (*m > 0 && *b == NULL)) {
        fprintf(stderr, "Khong du bo nho de cap phat.\n");
        free(*a);
        free(*b);
        *a = NULL;
        *b = NULL;
        fclose(f);
        return 0;
    }

    for (int i = 0; i < *n; ++i) {
        if (fscanf(f, "%d", &(*a)[i]) != 1) {
            fprintf(stderr, "Khong doc du du lieu day a.\n");
            free(*a);
            free(*b);
            *a = NULL;
            *b = NULL;
            fclose(f);
            return 0;
        }
    }

    for (int i = 0; i < *m; ++i) {
        if (fscanf(f, "%d", &(*b)[i]) != 1) {
            fprintf(stderr, "Khong doc du du lieu day b.\n");
            free(*a);
            free(*b);
            *a = NULL;
            *b = NULL;
            fclose(f);
            return 0;
        }
    }

    fclose(f);

    printf("Day a: ");
    for (int i = 0; i < *n; ++i) {
        printf("%d ", (*a)[i]);
    }

    printf("\nDay b: ");
    for (int i = 0; i < *m; ++i) {
        printf("%d ", (*b)[i]);
    }
    printf("\n");

    return 1;
}

int timMax(const int *arr, int size) {
    int max = arr[0];

    for (int i = 1; i < size; ++i) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }

    return max;
}

int soSanhGiamDan(const void *x, const void *y) {
    int a = *(const int *)x;
    int b = *(const int *)y;

    // Tránh trả về a - b vì phép trừ có thể gây tràn số nguyên.
    return (a < b) - (a > b);
}

void sapXepVaIn(int *arr, int size, char tenDay) {
    if (size > 1) {
        qsort(arr, (size_t)size, sizeof(*arr), soSanhGiamDan);
    }

    printf("Day %c giam dan: ", tenDay);
    for (int i = 0; i < size; ++i) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main(void) {
    int *a = NULL;
    int *b = NULL;
    int n = 0;
    int m = 0;

    printf("--- Yeu cau 1: Doc va in du lieu ---\n");
    if (!docFileVaIn("input.txt", &a, &n, &b, &m)) {
        return 1;
    }

    printf("\n--- Yeu cau 2: Tim Max ---\n");
    if (n > 0) {
        printf("Max cua day a: %d\n", timMax(a, n));
    } else {
        printf("Day a rong, khong co gia tri lon nhat.\n");
    }

    if (m > 0) {
        printf("Max cua day b: %d\n", timMax(b, m));
    } else {
        printf("Day b rong, khong co gia tri lon nhat.\n");
    }

    printf("\n--- Yeu cau 3: Sap xep va in ---\n");
    sapXepVaIn(a, n, 'a');
    sapXepVaIn(b, m, 'b');

    free(a);
    free(b);
    return 0;
}