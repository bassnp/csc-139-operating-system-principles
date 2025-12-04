#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <io.h>
#include <fcntl.h>

int main(int argc, char *argv[]) {
    // IT TOOK FOREVER BUT THIS ONE FILE FORMATTING FIX CAUSED ME SO MANY ISSUES
    _setmode(_fileno(stdout), _O_BINARY);

    if (argc == 1) {
        printf("wgrep: searchterm [file ...]\n");
        exit(1);
    }
    
    char *search_term = argv[1];
    
    // if only the term is given
    if (argc == 2) {
        char *line = NULL;
        size_t len = 0;
        size_t next_line;
        
        // use stdin
        while ((next_line = getline(&line, &len, stdin)) != -1) {
            // check each line
            if (strstr(line, search_term) != NULL) {
                printf("%s", line);
            }
        }
        
        // easy clean
        if (line != NULL) {
            free(line);
        }
    }
    else 
    {
        // go through all the files
        for (int i = 2; i < argc; i++) {
            FILE *fp = fopen(argv[i], "r");
            if (fp == NULL)  {
                printf("wgrep: cannot open file\n");
                exit(1);
            }
            
            char *line = NULL;
            size_t len = 0;
            size_t read;
            
            // use file pointer
            while ((read = getline(&line, &len, fp)) != -1) {
                // check each line
                if (strstr(line, search_term) != NULL) {
                    printf("%s", line);
                }
            }
            
            if (line != NULL) {
                free(line);
            }

            fclose(fp);
        }
    }

    return 0;
}
