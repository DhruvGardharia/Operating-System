#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

// ------------------------------
// Function: Bubble Sort
// ------------------------------
void bubbleSort(int arr[], int n) {
    int i, j, temp;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// ------------------------------
// Function: Insertion Sort
// ------------------------------
void insertionSort(int arr[], int n) {
    int i, key, j;
    for (i = 1; i < n; i++) {
        key = arr[i];
        j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

// ------------------------------
// Function: Display Array
// ------------------------------
void displayArray(int arr[], int n) {
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

// ------------------------------
// MAIN FUNCTION
// ------------------------------
int main() {
    int n;
    printf("Enter number of elements: ");
    scanf("%d", &n);

    int arr[n];
    printf("Enter %d integers:\n", n);
    for (int i = 0; i < n; i++)
        scanf("%d", &arr[i]);

    pid_t pid = fork();  // create child process

    if (pid < 0) {
        printf("Fork failed!\n");
        return 1;
    }

    // --------------------------
    // CHILD PROCESS
    // --------------------------
    else if (pid == 0) {
        printf("\n--- Child Process (PID: %d) ---\n", getpid());
        printf("Performing Insertion Sort...\n");
        insertionSort(arr, n);
        printf("Child: Sorted array (Insertion Sort): ");
        displayArray(arr, n);

        // ORPHAN demonstration
        printf("\nChild sleeping for 10 seconds (Orphan demo)...\n");
        sleep(10);
        printf("Child process completed.\n");
        exit(0);
    }

    // --------------------------
    // PARENT PROCESS
    // --------------------------
    else {
        printf("\n--- Parent Process (PID: %d) ---\n", getpid());
        printf("Performing Bubble Sort...\n");
        bubbleSort(arr, n);
        printf("Parent: Sorted array (Bubble Sort): ");
        displayArray(arr, n);

        // ZOMBIE demonstration
        printf("\nParent sleeping for 10 seconds (Zombie demo)...\n");
        sleep(10);

        // Wait for child
        int status;
        wait(&status);
        printf("Parent: Child process finished (reaped).\n");
    }

    return 0;
}
