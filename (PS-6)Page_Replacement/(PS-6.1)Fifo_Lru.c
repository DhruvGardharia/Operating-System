#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_REF_LEN 20
#define MAX_PAGES 10
#define MAX_FRAMES 7

// Function to generate random reference string
void generate_reference_string(int ref[], int n) {
    srand(time(NULL));
    for (int i = 0; i < n; i++) {
        ref[i] = rand() % MAX_PAGES;
    }
}

// Function to check if page is in frame
int is_in_frame(int frames[], int fcount, int page) {
    for (int i = 0; i < fcount; i++) {
        if (frames[i] == page)
            return 1;
    }
    return 0;
}

// FIFO Algorithm
int fifo_page_faults(int ref[], int ref_len, int frame_count) {
    int frames[MAX_FRAMES];
    int front = 0, count = 0, faults = 0;

    for (int i = 0; i < frame_count; i++)
        frames[i] = -1;

    for (int i = 0; i < ref_len; i++) {
        int page = ref[i];

        if (!is_in_frame(frames, frame_count, page)) {
            frames[front] = page;
            front = (front + 1) % frame_count;
            faults++;
        }
    }
    return faults;
}

// LRU Algorithm
int lru_page_faults(int ref[], int ref_len, int frame_count) {
    int frames[MAX_FRAMES];
    int time_stamp[MAX_FRAMES];
    int faults = 0, time = 0;

    for (int i = 0; i < frame_count; i++) {
        frames[i] = -1;
        time_stamp[i] = 0;
    }

    for (int i = 0; i < ref_len; i++) {
        int page = ref[i];
        int found = 0;

        // Check if page already in frame
        for (int j = 0; j < frame_count; j++) {
            if (frames[j] == page) {
                found = 1;
                time_stamp[j] = time++;
                break;
            }
        }

        // Page fault
        if (!found) {
            int min_time = 9999, pos = 0;
            for (int j = 0; j < frame_count; j++) {
                if (frames[j] == -1) { pos = j; break; }
                if (time_stamp[j] < min_time) {
                    min_time = time_stamp[j];
                    pos = j;
                }
            }
            frames[pos] = page;
            time_stamp[pos] = time++;
            faults++;
        }
    }
    return faults;
}

int main() {
    int ref[MAX_REF_LEN];
    int ref_len = MAX_REF_LEN;

    generate_reference_string(ref, ref_len);

    printf("Random Page Reference String:\n");
    for (int i = 0; i < ref_len; i++)
        printf("%d ", ref[i]);
    printf("\n\n");

    printf("Frames\tFIFO Faults\tLRU Faults\n");
    printf("---------------------------------\n");
    for (int frames = 1; frames <= MAX_FRAMES; frames++) {
        int fifo_faults = fifo_page_faults(ref, ref_len, frames);
        int lru_faults = lru_page_faults(ref, ref_len, frames);
        printf("%d\t%d\t\t%d\n", frames, fifo_faults, lru_faults);
    }

    return 0;
}
