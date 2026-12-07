#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

void childTask(int i) {
    char name[100];

    printf("Child %d: Enter your name: ", i);
    scanf("%99s", name);

    printf("Child %d: Your name is %s\n", i, name);
}

void parentTask() {
    printf("Job is done\n");
}

int main(void) {

    for(int i = 1; i <= 4; i++) {

        pid_t pid = fork();

        if(pid == 0) {
            childTask(i);
            exit(EXIT_SUCCESS);
        }
        else if(pid > 0) {
            wait(NULL);
        }
        else {
            perror("fork");
            exit(EXIT_FAILURE);
        }
    }

    parentTask();

    return EXIT_SUCCESS;
}
