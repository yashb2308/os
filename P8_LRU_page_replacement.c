#include <stdio.h>

int main() {
    int n, frames, i, j, k, page_faults = 0;
    printf("Enter number of pages: ");
    scanf("%d", &n);

    int pages[n];
    printf("Enter page reference string:\n");
    for(i = 0; i < n; i++)
        scanf("%d", &pages[i]);

    printf("Enter number of frames: ");
    scanf("%d", &frames);

    int mem[frames];
    int last_used[frames];  // track usage
    for(i = 0; i < frames; i++)
        mem[i] = -1;         // initialize memory
    for(i = 0; i < frames; i++)
        last_used[i] = -1;   // initialize usage

    int time = 0;

    printf("\nPage Replacement Process:\n");
    for(i = 0; i < n; i++) {
        int flag = 0;
        time++;
        // Check if page is already in memory (hit)
        for(j = 0; j < frames; j++) {
            if(mem[j] == pages[i]) {
                flag = 1; 
                last_used[j] = time; // update last used time
                break;
            }
        }

        if(flag == 0) { // page fault
            int lru_index = 0;
            int min_time = last_used[0];
            // Find LRU page
            for(j = 1; j < frames; j++) {
                if(last_used[j] < min_time) {
                    min_time = last_used[j];
                    lru_index = j;
                }
            }

            // Replace page
            mem[lru_index] = pages[i];
            last_used[lru_index] = time;
            page_faults++;
        }

        // Display current memory
        printf("After accessing page %d: ", pages[i]);
        for(j = 0; j < frames; j++) {
            if(mem[j] != -1)
                printf("%d ", mem[j]);
        }
        if(flag == 0)
            printf("<-- Page Fault");
        printf("\n");
    }

    printf("\nTotal Page Faults = %d\n", page_faults);
    printf("Total Hits = %d\n", n - page_faults);

    return 0;
}