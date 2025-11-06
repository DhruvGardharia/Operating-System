#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <unistd.h>

#define SHM_SIZE 1024

int main() {
    key_t key;
    int shmid;
    char *str;

    // Generate same key as server
    key = ftok("shmfile", 65);
    if (key == -1) {
        perror("ftok");
        exit(1);
    }

    // Locate the shared memory
    shmid = shmget(key, SHM_SIZE, 0666);
    if (shmid == -1) {
        perror("shmget");
        exit(1);
    }

    // Attach to shared memory
    str = (char*) shmat(shmid, NULL, 0);
    if (str == (char*)(-1)) {
        perror("shmat");
        exit(1);
    }

    printf("Client: Message read from shared memory: %s\n", str);

    // Signal server that message has been read
    str[0] = '*';

    // Detach from shared memory
    shmdt(str);

    printf("Client: Message read successfully. Signaled server.\n");

    return 0;
}
