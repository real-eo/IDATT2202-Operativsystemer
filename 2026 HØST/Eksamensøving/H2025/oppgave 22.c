#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/#####.h>                                  // wait                 (Include `waitpid()` from `sys/wait.h`)

#define MAX_LINE 80
#define TOKEN_DELIM " \t\r\n\a"

void parse_command(char *line, char **args) {
    char *token;
    int i = 0;
    token = strtok(line, TOKEN_DELIM);

    while (token != NULL) {
        args[i++] = token;
        token = strtok(NULL, TOKEN_DELIM);
    }

    args[i] = NULL;
}

int main(void) {
    ##### line[MAX_LINE];                               // char                 (Create line buffer)
    char *args[MAX_LINE/2 + 1];

    int status;
    
    pid_t pid;
    
    ##### (1) {                                         // while                (Mainloop)
        #####("simple_shell> ");                        // printf               (Display "simple_shell> " in terminal)

        if (!fgets(line, MAX_LINE, stdin))
            break;
        
        parse_command(line, args);
        
        if (##### == NULL)                              // args                 (Check if args got input)
            continue;

        pid = #####();                                  // fork                 (Fork parent)
        
        if (pid < 0) {
            perror("Error");
            exit(EXIT_FAILURE);

        } else if (pid == #####) {                      // 0                    (Only forked child processes have pid 0 on linux)
            if (#####(args[0], args) == -1) {           // execvp               (Change program TEXT)
                perror("Error");
                exit(EXIT_FAILURE);
            }
        } else {
            ##### (pid, &status, 0);                    // waitpid              (Await child process returning as parent)
        }
    }

    ##### 0;                                            // return               (Successfuly exit parent)
}

