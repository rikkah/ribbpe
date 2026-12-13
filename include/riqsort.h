#ifndef RIQSORT_H
#define RIQSORT_H
#include <stddef.h>

int riqsort(int *arr, size_t len);
#ifdef RIQSORT_TEST
int main() {
    int arr[100] = {
        12, 5, 78, 34, 90, 23, 67, 45, 89, 10,
        56, 3, 99, 41, 72, 18, 64, 37, 81, 26,
        53, 8, 95, 14, 69, 42, 87, 31, 76, 20,
        58, 6, 92, 39, 74, 16, 61, 48, 83, 28,
        50, 1, 97, 35, 70, 22, 66, 44, 85, 11,
        55, 4, 88, 33, 79, 19, 63, 47, 91, 25,
        52, 9, 94, 38, 71, 15, 60, 49, 84, 30,
        57, 2, 96, 36, 73, 21, 65, 46, 86, 13,
        54, 7, 93, 40, 77, 17, 62, 43, 82, 27,
        51, 0, 98, 32, 75, 24, 68, 29, 80, 100
    };
    riqsort(arr, sizeof(arr)/sizeof(int));
    for (size_t i = 0; i < sizeof(arr)/sizeof(int); i++) {
        printf("%d ", arr[i]);
    }
    return 0;
}
#endif
#endif

#ifdef RIQSORT_IMPLEMENTATION
#include <stdio.h>

#define SWAP(a, b) \
    typeof(a) temp = a; \
    a = b; \
    b = temp; \

int riqsort(int *arr, size_t len) {
    if (len == 0 || len == 1) {
        return 0;
    }

    size_t small_ptr; size_t big_ptr;
    int v = arr[0];
    small_ptr = 0;
    big_ptr = len - 1;

    for (size_t i = 0; i <= big_ptr;) {
        if (arr[i] < v) {
            SWAP(arr[i], arr[small_ptr]);
            small_ptr++;
            i++;
        }
        else if (arr[i] == v) i++;
        else {
            SWAP(arr[i], arr[big_ptr]);
            if (i != big_ptr) big_ptr--;
            else break;
        }
    }

    riqsort(arr, small_ptr);
    riqsort(&arr[big_ptr], len - big_ptr);
    return 0;
}
#endif
