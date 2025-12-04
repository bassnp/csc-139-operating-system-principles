#include <stdio.h>
#include <stdlib.h>
#include <io.h>
#include <fcntl.h>

int main(int argc, char *argv[]) {
    // IT TOOK FOREVER BUT THIS ONE FILE FORMATTING FIX CAUSED ME SO MANY ISSUES
    _setmode(_fileno(stdout), _O_BINARY);

    if (argc == 1) {
        printf("wzip: file1 [file2 ...]\n");
        exit(1);
    }
    
    int j, curr_char;
    int is_first = 1;
    
    // go through all the files
    for (int i = 1; i < argc; i++) {
        FILE *fp = fopen(argv[i], "r");
        if (fp == NULL)  {
            printf("wzip: cannot open file\n");
            exit(1);
        }
        
        int c;
        while ((c = fgetc(fp)) != EOF) { 
            if (is_first == 1) {
                curr_char = c;
                j = 1;
                is_first = 0;
            } 
            else 
            {
                if (c == curr_char) 
                    j = j + 1;
                else 
                {
                    // output the total and the char
                    fwrite(&j, sizeof(int), 1, stdout);
                    fwrite(&curr_char, sizeof(char), 1, stdout);
                    
                    // reset for the next
                    curr_char = c;
                    j = 1;
                }
            }
        }
        
        fclose(fp);
    }
    
    // cherry on top
    if (is_first == 0)  {
        fwrite(&j, sizeof(int), 1, stdout);
        fwrite(&curr_char, sizeof(char), 1, stdout);
    }
    
    return 0;
}
