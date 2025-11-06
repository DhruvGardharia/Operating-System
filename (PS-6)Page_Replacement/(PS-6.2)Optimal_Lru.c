#include <stdio.h>
#include <stdlib.h>

#define REF_STR_SIZE 13  // Reference string length

// Given reference string
int reference_string[REF_STR_SIZE] = {1, 2, 3, 4, 1, 2, 5, 1, 1, 2, 3, 4, 5};

// Function to check if a page is already present in frames
int isPresent(int frames[], int page, int frame_count) {
    for (int i = 0; i < frame_count; i++) {
        if (frames[i] == page)
            return 1;
    }
    return 0;
}

// Function to find index of page to replace using Optimal algorithm
int predict(int frames[], int frame_count, int index) {
    int farthest = index, pos = -1;

    for (int i = 0; i < frame_count; i++) {
        int j;
        for (j = index; j < REF_STR_SIZE; j++) {
            if (frames[i] == reference_string[j]) {
                if (j > farthest) {
                    farthest = j;
                    pos = i;
                }
                break;
            }
        }
        if (j == REF_STR_SIZE) // Page not used again
            return i;
    }
    return (pos == -1) ? 0 : pos;
}

// Function to simulate Optimal Page Replacement
void optimalPageReplacement(int frame_count) {
    int frames[10];
    int page_faults = 0;
    int filled = 0;

    printf("\nOPTIMAL ALGORITHM (Frame size = %d):\n", frame_count);
    for (int i = 0; i < frame_count; i++)
        frames[i] = -1;

    for (int i = 0; i < REF_STR_SIZE; i++) {
        if (!isPresent(frames, reference_string[i], frame_count)) {
            if (filled < frame_count) {
                frames[filled++] = reference_string[i];
            } else {
                int pos = predict(frames, frame_count, i + 1);
                frames[pos] = reference_string[i];
            }
            page_faults++;
        }

        printf("After page %d: ", reference_string[i]);
        for (int j = 0; j < frame_count; j++) {
            if (frames[j] == -1)
                printf("- ");
            else
                printf("%d ", frames[j]);
        }
        printf("\n");
    }

    printf("Total Page Faults (OPTIMAL): %d\n", page_faults);
}

// Function to find least recently used page index
int findLRU(int time[], int frame_count) {
    int min = time[0], pos = 0;
    for (int i = 1; i < frame_count; i++) {
        if (time[i] < min) {
            min = time[i];
            pos = i;
        }
    }
    return pos;
}

// Function to simulate LRU Page Replacement
void LRUPageReplacement(int frame_count) {
    int frames[10], time[10];
    int counter = 0, page_faults = 0;
    int i, j, pos;

    for (i = 0; i < frame_count; i++) {
        frames[i] = -1;
    }

    printf("\nLRU ALGORITHM (Frame size = %d):\n", frame_count);

    for (i = 0; i < REF_STR_SIZE; ++i) {
        if (!isPresent(frames, reference_string[i], frame_count)) {
            if (i < frame_count) {
                frames[i] = reference_string[i];
                time[i] = ++counter;
            } else {
                pos = findLRU(time, frame_count);
                frames[pos] = reference_string[i];
                time[pos] = ++counter;
            }
            page_faults++;
        } else {
            for (j = 0; j < frame_count; j++) {
                if (frames[j] == reference_string[i])
                    time[j] = ++counter;
            }
        }

        printf("After page %d: ", reference_string[i]);
        for (j = 0; j < frame_count; j++) {
            if (frames[j] == -1)
                printf("- ");
            else
                printf("%d ", frames[j]);
        }
        printf("\n");
    }

    printf("Total Page Faults (LRU): %d\n", page_faults);
}

int main() {
    printf("Page Reference String: ");
    for (int i = 0; i < REF_STR_SIZE; i++)
        printf("%d ", reference_string[i]);
    printf("\n");

    // Run both algorithms for frame size 3 and 4
    optimalPageReplacement(3);
    LRUPageReplacement(3);

    optimalPageReplacement(4);
    LRUPageReplacement(4);

    return 0;
}
