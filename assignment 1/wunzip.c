#include <stdio.h>
#include <stdlib.h>
#include <io.h>
#include <fcntl.h>

int main(int argc, char *argv[]) {
    // IT TOOK FOREVER BUT THIS ONE FILE FORMATTING FIX CAUSED ME SO MANY ISSUES
    _setmode(_fileno(stdout), _O_BINARY);

    if (argc == 1) {
        printf("wunzip: file1 [file2 ...]\n");
        exit(1);
    }
    
    // go through all the files
    for (int i = 1; i < argc; i++) {
        FILE *fp;
        fp = fopen(argv[i], "rb");
        if(fp == NULL) {
            printf("wunzip: cannot open file\n");
            exit(1);
        }
        
        int count;
        char c;
        
        // read the file and unzip it
        while (fread(&count, sizeof(int), 1, fp) == 1) {
            if (fread(&c, sizeof(char), 1, fp) == 1) {
                // unzip count times
                for(int j = 0; j < count; j++) {
                    printf("%c", c);
                }
            }
        }
        
        fclose(fp);
    }
    
    return 0;
}
