#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to sort
void sort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (arr[j] > arr[j + 1]) {
                int t = arr[j]; arr[j] = arr[j + 1]; arr[j + 1] = t;
            }
}

// ---------- SSTF ----------
void SSTF(int req[], int n, int head) {
    int done[n], total = 0, pos = head;
    for (int i = 0; i < n; i++) done[i] = 0;

    printf("\n--- SSTF Disk Scheduling ---\nHead moves: %d", head);
    for (int i = 0; i < n; i++) {
        int min = 1e9, idx = -1;
        for (int j = 0; j < n; j++) {
            if (!done[j]) {
                int dist = abs(req[j] - pos);
                if (dist < min) { min = dist; idx = j; }
            }
        }
        total += abs(req[idx] - pos);
        pos = req[idx];
        done[idx] = 1;
        printf(" -> %d", pos);
    }
    printf("\nTotal Seek Time (SSTF): %d\n", total);
}

// ---------- SCAN ----------
void SCAN(int req[], int n, int head, int disk_size) {
    sort(req, n);
    int total = 0, idx = 0;

    while (idx < n && req[idx] < head) idx++;

    printf("\n--- SCAN Disk Scheduling ---\nHead moves: %d", head);

    // Move right (away from spindle)
    for (int i = idx; i < n; i++) {
        total += abs(req[i] - head);
        head = req[i];
        printf(" -> %d", head);
    }

    // Then reverse direction
    total += abs((disk_size - 1) - head);
    head = disk_size - 1;
    printf(" -> %d", head);

    for (int i = idx - 1; i >= 0; i--) {
        total += abs(req[i] - head);
        head = req[i];
        printf(" -> %d", head);
    }

    printf("\nTotal Seek Time (SCAN): %d\n", total);
}

// ---------- C-LOOK ----------
void CLOOK(int req[], int n, int head) {
    sort(req, n);
    int total = 0, idx = 0;

    while (idx < n && req[idx] < head) idx++;

    printf("\n--- C-LOOK Disk Scheduling ---\nHead moves: %d", head);

    // Move right
    for (int i = idx; i < n; i++) {
        total += abs(req[i] - head);
        head = req[i];
        printf(" -> %d", head);
    }

    // Jump to the first request (circular movement)
    if (idx > 0) {
        total += abs(head - req[0]);
        head = req[0];
        printf(" -> %d", head);

        for (int i = 1; i < idx; i++) {
            total += abs(req[i] - head);
            head = req[i];
            printf(" -> %d", head);
        }
    }

    printf("\nTotal Seek Time (C-LOOK): %d\n", total);
}

// ---------- MAIN ----------
int main() {
    int n, head, disk_size;

    printf("Enter number of requests: ");
    scanf("%d", &n);
    int req[n];
    printf("Enter request sequence: ");
    for (int i = 0; i < n; i++) scanf("%d", &req[i]);

    printf("Enter initial head position: ");
    scanf("%d", &head);

    printf("Enter disk size (max cylinder number + 1): ");
    scanf("%d", &disk_size);

    SSTF(req, n, head);
    SCAN(req, n, head, disk_size);
    CLOOK(req, n, head);

    return 0;
}
