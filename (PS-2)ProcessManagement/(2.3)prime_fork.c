#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <errno.h>

// Function to check if a number is prime
int isPrime(int num) {
    if (num <= 1)
        return 0;
    for (int i = 2; i * i <= num; i++) {
        if (num % i == 0)
            return 0;
    }
    return 1;
}

int main(int argc, char *argv[]) {
    // 1️⃣ Validate command-line argument
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <positive integer>\n", argv[0]);
        exit(1);
    }

    int n = atoi(argv[1]);  // Convert string to int

    if (n <= 0) {
        fprintf(stderr, "Error: Please enter a positive integer.\n");
        exit(1);
    }

    // 2️⃣ Create child process
    pid_t pid = fork();

    if (pid < 0) {
        perror("Fork failed");
        exit(1);
    }

    // 3️⃣ Child process: generate prime numbers
    else if (pid == 0) {
        printf("\nChild Process (PID: %d): Generating first %d prime numbers...\n", getpid(), n);

        int count = 0, num = 2;
        while (count < n) {
            if (isPrime(num)) {
                printf("%d ", num);
                count++;
            }
            num++;
        }
        printf("\nChild Process finished generating primes.\n");
        exit(0); // Child exits
    }

    // 4️⃣ Parent process: waits for child to complete
    else {
        printf("Parent Process (PID: %d): Waiting for child (PID: %d)...\n", getpid(), pid);
        wait(NULL); // Wait for child to finish
        printf("Parent Process: Child completed. Exiting.\n");
    }

    return 0;
}
