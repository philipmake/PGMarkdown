#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#include "tokens.c"
#include "tokenizer.c"

char* curr;
char* list;

int main()
{
    printf("Starting markdown parser.....\n");

    // open file

    FILE* fd = fopen("files/test.md", "r");
    if (fd == NULL)
    {
        printf("Error opening file!\n");
    }

    // Sets the file position to the end of the file descriptor
    fseek(fd, 0, SEEK_END);
    //  This function returns the current file 
    // position of the stream stream.
    long fsize = ftell(fd); 
    // The rewind function positions the stream 
    // stream at the beginning of the file. 
    rewind(fd);

    // allocate buffer
    char *buf = (char *)malloc(fsize+1);
    if (buf == NULL)
    {
        printf("Memory allocation failed.\n");
        fclose(fd);
        return -1;
    }
    
    // read into buffer
    size_t  read = fread(buf, 1, fsize, fd);
    if (read == 0)
    {
        printf("Failed to read to buffer\n");
    }

    curr = buf;
    fclose(fd);

    tokenizer(buf);

    return 0;
}