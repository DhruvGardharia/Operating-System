#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

// Bubble sort function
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

int main() {
    int n;
    printf("Enter number of elements: ");
    scanf("%d", &n);

    int arr[n];
    printf("Enter %d integers:\n", n);
    for (int i = 0; i < n; i++)
        scanf("%d", &arr[i]);

    // Sort the array
    bubbleSort(arr, n);
    printf("Parent: Sorted array: ");
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");

    // Ask for element to search
    int key;
    printf("Enter element to search: ");
    scanf("%d", &key);

    pid_t pid = fork();

    if (pid < 0) {
        perror("Fork failed");
        exit(1);
    }
    else if (pid == 0) {
        // ---------- CHILD PROCESS ----------
        printf("\nChild Process Executing...\n");

        // Convert integers to strings to pass via execve
        char *args[n + 3]; // program name + n elements + key + NULL
        args[0] = "./child_search"; // program to execute

        for (int i = 0; i < n; i++) {
            char *num = malloc(10);
            sprintf(num, "%d", arr[i]);
            args[i + 1] = num;
        }

        // Add search key
        char *search_key = malloc(10);
        sprintf(search_key, "%d", key);
        args[n + 1] = search_key;

        // Terminate args with NULL
        args[n + 2] = NULL;

        // Execute new program
        execve("./child_search", args, NULL);

        perror("execve failed");
        exit(1);
    }
    else {
        // ---------- PARENT PROCESS ----------
        wait(NULL);
        printf("\nParent: Child process finished.\n");
    }

    return 0;
}
