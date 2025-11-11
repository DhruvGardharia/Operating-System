#include <stdio.h>
#include <stdlib.h>

void sort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (arr[j] > arr[j + 1]) {
                int t = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = t;
            }
}

int abs_diff(int a, int b) {
    return (a > b) ? (a - b) : (b - a);
}

void scan(int req[], int n, int head, int disk_size) {
    int total = 0;
    sort(req, n);
    printf("\nSCAN Sequence: %d ", head);

    int pos = 0;
    while (pos < n && req[pos] < head)
        pos++;

    // Move toward higher cylinders first
    for (int i = pos; i < n; i++) {
        total += abs_diff(head, req[i]);
        head = req[i];
        printf("→ %d ", req[i]);
    }

    // Go till the end (499)
    total += abs_diff(head, disk_size - 1);
    head = disk_size - 1;

    // Reverse and service lower requests
    for (int i = pos - 1; i >= 0; i--) {
        total += abs_diff(head, req[i]);
        head = req[i];
        printf("→ %d ", req[i]);
    }

    printf("\nTotal Head Movement (SCAN): %d", total);
    printf("\nAverage Seek Distance (SCAN): %.2f\n", (float)total / n);
}

void look(int req[], int n, int head) {
    int total = 0;
    sort(req, n);
    printf("\nLOOK Sequence: %d ", head);

    int pos = 0;
    while (pos < n && req[pos] < head)
        pos++;

    // Move upward
    for (int i = pos; i < n; i++) {
        total += abs_diff(head, req[i]);
        head = req[i];
        printf("→ %d ", req[i]);
    }

    // Reverse directly to lowest request
    for (int i = pos - 1; i >= 0; i--) {
        total += abs_diff(head, req[i]);
        head = req[i];
        printf("→ %d ", req[i]);
    }

    printf("\nTotal Head Movement (LOOK): %d", total);
    printf("\nAverage Seek Distance (LOOK): %.2f\n", (float)total / n);
}

int main() {
    int requests[] = {20, 229, 39, 450, 18, 145, 120, 380, 20, 250};
    int n = sizeof(requests) / sizeof(requests[0]);
    int head = 185;
    int disk_size = 500;

    printf("Initial Head Position: %d\n", head);
    printf("Requests: ");
    for (int i = 0; i < n; i++)
        printf("%d ", requests[i]);
    printf("\n");

    scan(requests, n, head, disk_size);
    look(requests, n, head);

    return 0;
}
