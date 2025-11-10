// parent.c
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

void bubble_sort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
}

int main() {
    int n;
    printf("Enter number of elements: ");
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
        // CHILD PROCESS
        printf("\n[Child] Created. Waiting for execve...\n");
        // Child will be replaced by execve() below in parent
    } 
    else {
        // PARENT PROCESS
        bubble_sort(arr, n);
        printf("\n[Parent] Sorted Array: ");
        for (int i = 0; i < n; i++)
            printf("%d ", arr[i]);
        printf("\n");

        // Convert integers to strings for execve()
        char *args[n + 2];
        args[0] = "./child";  // program to execute next

        for (int i = 0; i < n; i++) {
            char *num = malloc(10);
            sprintf(num, "%d", arr[i]);
            args[i + 1] = num;
        }
        args[n + 1] = NULL;

        // Replace child process with new program (child.c)
        execve("./child", args, NULL);

        // If execve fails
        perror("execve failed");
    }

    wait(NULL);
    return 0;
}
