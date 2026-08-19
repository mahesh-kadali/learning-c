#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void) {
    char input[1024];
    
    while (1) {
        printf("myshell> ");
        if (!fgets(input, sizeof(input), stdin)) break;
        
        input[strcspn(input, "\n")] = 0;
        if (strcmp(input, "exit") == 0) break;
        
        pid_t pid = fork();
        if (pid == 0) {
            char *args[] = {input, NULL};
            execvp(args[0], args);
            perror("Execution failed");
            exit(1);
        } else if (pid > 0) {
            wait(NULL);
        }
    }
    return 0;
}
