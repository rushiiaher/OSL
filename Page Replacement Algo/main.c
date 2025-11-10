#include <stdio.h>

int findLRU(int time[], int n) {
    int min = time[0], pos = 0;
    for (int i = 1; i < n; i++)
        if (time[i] < min) { min = time[i]; pos = i; }
    return pos;
}

int main() {
    int n, f;
    printf("Enter number of pages: ");
    scanf("%d", &n);
    int pages[n];
    printf("Enter page reference string: ");
    for (int i = 0; i < n; i++) scanf("%d", &pages[i]);

    printf("Enter frame size (minimum 3): ");
    scanf("%d", &f);
    if (f < 3) f = 3;

    int frame[f], count = 0, time[f], faults, pos;

    // ---------- FCFS ----------
    faults = 0;
    for (int i = 0; i < f; i++) frame[i] = -1;
    printf("\n--- FCFS Page Replacement ---\n");
    for (int i = 0; i < n; i++) {
        int found = 0;
        for (int j = 0; j < f; j++)
            if (frame[j] == pages[i]) { found = 1; break; }
        if (!found) {
            frame[count % f] = pages[i];
            count++;
            faults++;
        }
        printf("Page %d -> ", pages[i]);
        for (int j = 0; j < f; j++) printf("%d ", frame[j]);
        printf("\n");
    }
    printf("Total Page Faults (FCFS): %d\n", faults);

    // ---------- LRU ----------
    for (int i = 0; i < f; i++) frame[i] = -1;
    faults = 0;
    printf("\n--- LRU Page Replacement ---\n");
    for (int i = 0; i < n; i++) {
        int found = 0;
        for (int j = 0; j < f; j++)
            if (frame[j] == pages[i]) { found = 1; time[j] = i; break; }

        if (!found) {
            int empty = -1;
            for (int j = 0; j < f; j++)
                if (frame[j] == -1) { empty = j; break; }

            if (empty != -1)
                pos = empty;
            else
                pos = findLRU(time, f);

            frame[pos] = pages[i];
            time[pos] = i;
            faults++;
        }
        printf("Page %d -> ", pages[i]);
        for (int j = 0; j < f; j++) printf("%d ", frame[j]);
        printf("\n");
    }
    printf("Total Page Faults (LRU): %d\n", faults);

    // ---------- OPTIMAL ----------
    for (int i = 0; i < f; i++) frame[i] = -1;
    faults = 0;
    printf("\n--- Optimal Page Replacement ---\n");
    for (int i = 0; i < n; i++) {
        int found = 0;
        for (int j = 0; j < f; j++)
            if (frame[j] == pages[i]) { found = 1; break; }

        if (!found) {
            int replace = -1, farthest = i + 1;
            for (int j = 0; j < f; j++) {
                int next_use = -1;
                for (int k = i + 1; k < n; k++)
                    if (pages[k] == frame[j]) { next_use = k; break; }
                if (next_use == -1) { replace = j; break; }
                if (next_use > farthest) { farthest = next_use; replace = j; }
            }
            if (replace == -1) replace = 0;
            frame[replace] = pages[i];
            faults++;
        }
        printf("Page %d -> ", pages[i]);
        for (int j = 0; j < f; j++) printf("%d ", frame[j]);
        printf("\n");
    }
    printf("Total Page Faults (Optimal): %d\n", faults);

    return 0;
}
