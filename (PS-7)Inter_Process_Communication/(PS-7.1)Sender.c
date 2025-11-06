#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <unistd.h>

#define MAX 100

// Structure for message
struct msg_buffer {
    long msg_type;
    char msg_text[MAX];
};

int main() {
    key_t key;
    int msgid;
    struct msg_buffer message;

    // Generate unique key
    key = ftok("progfile", 65);

    // Create message queue and return id
    msgid = msgget(key, 0666 | IPC_CREAT);
    if (msgid == -1) {
        perror("msgget");
        exit(1);
    }

    printf("Message Queue Sender Started (Type 'exit' to stop)\n");

    while (1) {
        printf("\nEnter Message Type (integer): ");
        scanf("%ld", &message.msg_type);
        getchar();  // consume newline

        printf("Enter Message: ");
        fgets(message.msg_text, MAX, stdin);
        message.msg_text[strcspn(message.msg_text, "\n")] = '\0'; // remove newline

        // Exit condition
        if (strcmp(message.msg_text, "exit") == 0)
            break;

        // Send message
        if (msgsnd(msgid, &message, sizeof(message.msg_text), 0) == -1) {
            perror("msgsnd");
            exit(1);
        }

        printf("Message sent successfully!\n");
    }

    printf("Sender exited.\n");
    return 0;
}
