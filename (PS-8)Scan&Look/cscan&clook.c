#include <stdio.h>
#include <stdlib.h>

void sort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
}

int abs_diff(int a, int b) {
    return (a > b) ? (a - b) : (b - a);
}

void cscan(int req[], int n, int head, int disk_size) {
    int total = 0;
    sort(req, n);
    printf("\nC-SCAN Order: %d ", head);

    int i, pos = 0;
    while (pos < n && req[pos] < head)
        pos++;

    // Move towards 499
    for (i = pos; i < n; i++) {
        total += abs_diff(head, req[i]);
        head = req[i];
        printf("→ %d ", req[i]);
    }

    // Jump to 0 (via end)
    total += abs_diff(head, disk_size - 1);
    total += disk_size - 1;  // jump from 499 → 0 (counted here)
    head = 0;

    // Continue
    for (i = 0; i < pos; i++) {
        total += abs_diff(head, req[i]);
        head = req[i];
        printf("→ %d ", req[i]);
    }

    printf("\nTotal Head Movement (C-SCAN): %d", total);
    printf("\nAverage Seek Distance (C-SCAN): %.2f\n", (float)total / n);
}

void clook(int req[], int n, int head) {
    int total = 0;
    sort(req, n);
    printf("\nC-LOOK Order: %d ", head);

    int i, pos = 0;
    while (pos < n && req[pos] < head)
        pos++;

    // Move upward
    for (i = pos; i < n; i++) {
        total += abs_diff(head, req[i]);
        head = req[i];
        printf("→ %d ", req[i]);
    }

    // Jump directly to smallest request
    if (pos > 0) {
        total += abs_diff(head, req[0]);
        head = req[0];
        printf("→ %d ", req[0]);

        for (i = 1; i < pos; i++) {
            total += abs_diff(head, req[i]);
            head = req[i];
            printf("→ %d ", req[i]);
        }
    }

    printf("\nTotal Head Movement (C-LOOK): %d", total);
    printf("\nAverage Seek Distance (C-LOOK): %.2f\n", (float)total / n);
}

int main() {
    int requests[] = {10, 229, 39, 400, 18, 145, 120, 480, 20, 250};
    int n = sizeof(requests) / sizeof(requests[0]);
    int head = 85;
    int disk_size = 500;

    printf("Initial Head Position: %d\n", head);
    printf("Requests: ");
    for (int i = 0; i < n; i++)
        printf("%d ", requests[i]);
    printf("\n");

    cscan(requests, n, head, disk_size);
    clook(requests, n, head);

    return 0;
}
