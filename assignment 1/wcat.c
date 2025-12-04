#include <stdio.h>
#include <stdlib.h>
#include <io.h>
#include <fcntl.h>

int main(int argc, char *argv[]) {
    // IT TOOK FOREVER BUT THIS ONE FILE FORMATTING FIX CAUSED ME SO MANY ISSUES
    _setmode(_fileno(stdout), _O_BINARY);
    
    if (argc == 1) {
        return 0;
    }
    
    for (int i = 1; i < argc; i++) {
        FILE *fp = fopen(argv[i], "rb");
        if (fp == NULL) {
            printf("wcat: cannot open file\n");
            exit(1);
        }
        
        // byte by byte until end of file
        int c;
        while ((c = fgetc(fp)) != EOF) {
            putchar(c);
        }
        
        fclose(fp);
    }
    
    return 0;
}
