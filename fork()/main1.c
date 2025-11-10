#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

void bubble_sort(int a[], int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (a[j] > a[j + 1]) {
                int temp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = temp;
            }
}

int main() {
    int n;
    printf("Enter number of integers: ");
    scanf("%d", &n);

    int arr[n];
    printf("Enter %d integers: ", n);
    for (int i = 0; i < n; i++)
        scanf("%d", &arr[i]);

    pid_t pid = fork();

    if (pid < 0) {
        printf("Fork failed!\n");
        return 1;
    }

    if (pid == 0) {
        // Child process
        printf("\n[Child] PID=%d | PPID=%d\n", getpid(), getppid());
        bubble_sort(arr, n);
        printf("[Child] Sorted array: ");
        for (int i = 0; i < n; i++)
            printf("%d ", arr[i]);
        printf("\n[Child] Exiting (will be Zombie until parent waits)\n");
        exit(0);
    } 
    else {
        // Parent process
        printf("\n[Parent] PID=%d | Created Child PID=%d\n", getpid(), pid);
        sleep(3); // wait before calling wait() -> child becomes zombie
        wait(NULL); // removes zombie
        printf("[Parent] Child finished. No longer Zombie.\n");

        // Orphan state demo
        pid_t orphan_pid = fork();
        if (orphan_pid == 0) {
            printf("\n[Orphan Child] PID=%d | PPID=%d\n", getpid(), getppid());
            sleep(4);
            printf("[Orphan Child] Now my PPID=%d (parent exited) => I'm Orphan.\n", getppid());
            exit(0);
        } 
        else {
            printf("[Parent] Exiting now — will make above child an Orphan.\n");
            exit(0);
        }
    }

    return 0;
}
