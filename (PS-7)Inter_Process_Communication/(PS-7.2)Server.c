#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <unistd.h>

#define SHM_SIZE 1024  // 1KB shared memory size

int main() {
    key_t key;
    int shmid;
    char *str;

    // Generate a unique key
    key = ftok("shmfile", 65);
    if (key == -1) {
        perror("ftok");
        exit(1);
    }

    // Create shared memory segment
    shmid = shmget(key, SHM_SIZE, 0666 | IPC_CREAT);
    if (shmid == -1) {
        perror("shmget");
        exit(1);
    }

    // Attach to the shared memory
    str = (char*) shmat(shmid, NULL, 0);
    if (str == (char*)(-1)) {
        perror("shmat");
        exit(1);
    }

    printf("Server: Enter message to write in shared memory: ");
    fgets(str, SHM_SIZE, stdin);
    str[strcspn(str, "\n")] = '\0';  // remove newline

    printf("Server: Message written to shared memory.\n");
    printf("Server: Waiting for client to read message...\n");

    // Wait until client sets first byte to '*'
    while (str[0] != '*') {
        sleep(1);
    }

    // Detach and destroy shared memory
    shmdt(str);
    shmctl(shmid, IPC_RMID, NULL);

    printf("Server: Client has read the message. Shared memory deleted.\n");

    return 0;
}
