#include <stdio.h>

int main() {
    int n, m; // n = processes, m = resources
    printf("Enter number of processes: ");
    scanf("%d", &n);
    printf("Enter number of resources: ");
    scanf("%d", &m);

    int alloc[n][m], max[n][m], avail[m];
    printf("\nEnter Allocation Matrix:\n");
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            scanf("%d", &alloc[i][j]);

    printf("\nEnter Max Matrix:\n");
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            scanf("%d", &max[i][j]);

    printf("\nEnter Available Resources:\n");
    for (int j = 0; j < m; j++)
        scanf("%d", &avail[j]);

    int finish[n], safeSeq[n], ind = 0;
    for (int i = 0; i < n; i++) finish[i] = 0;

    int need[n][m];
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            need[i][j] = max[i][j] - alloc[i][j];

    for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {
            if (finish[i] == 0) {
                int flag = 0;
                for (int j = 0; j < m; j++)
                    if (need[i][j] > avail[j]) { flag = 1; break; }

                if (flag == 0) {
                    for (int j = 0; j < m; j++)
                        avail[j] += alloc[i][j];
                    safeSeq[ind++] = i;
                    finish[i] = 1;
                }
            }
        }
    }

    int safe = 1;
    for (int i = 0; i < n; i++)
        if (finish[i] == 0) safe = 0;

    if (safe) {
        printf("\nSystem is in SAFE state.\nSafe Sequence: ");
        for (int i = 0; i < n; i++) printf("P%d ", safeSeq[i]);
        printf("\n");
    } else
        printf("\nSystem is in UNSAFE state (Deadlock Possible).\n");

    return 0;
}
