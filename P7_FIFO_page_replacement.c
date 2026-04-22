#include <stdio.h>

int main() {
    int n, frames, i, j, k, flag, oldest = 0, page_faults = 0;

    printf("Enter number of pages: ");
    scanf("%d", &n);
    int pages[n];
    printf("Enter page reference string:\n");
    for(i = 0; i < n; i++) {
        scanf("%d", &pages[i]);
    }

    printf("Enter number of frames: ");
    scanf("%d", &frames);
    int mem[frames];
    for(i = 0; i < frames; i++)
        mem[i] = -1;  // initialize frames as empty

    printf("\nPage Replacement Process:\n");
    for(i = 0; i < n; i++) {
        flag = 0;
        // Check if page is already in memory (hit)
        for(j = 0; j < frames; j++) {
            if(mem[j] == pages[i]) {
                flag = 1; // hit
                break;
            }
        }

        // If page not found (fault)
        if(flag == 0) {
            mem[oldest] = pages[i];       // replace the oldest page
            oldest = (oldest + 1) % frames; // circular queue
            page_faults++;
        }

        // Display current memory state
        printf("After accessing page %d: ", pages[i]);
        for(j = 0; j < frames; j++) {
            if(mem[j] != -1)
                printf("%d ", mem[j]);
        }
        if(flag == 0)
            printf(" <-- Page Fault");
        printf("\n");
    }

    printf("\nTotal Page Faults = %d\n", page_faults);
    printf("Total Hits = %d\n", n - page_faults);

    return 0;
}