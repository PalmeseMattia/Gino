#include "./include/gino.h"
#include <stdio.h>

// TODO: manage some errors like file not found, no eof ecc...
// what happens with large files?
char *read_file(const char *source_path)
{
    FILE            *file;
    char            *file_content;
    unsigned long   length;

    file = fopen(source_path, "r");
    fseek(file, 0, SEEK_END);
    length = ftell(file);
    fseek(file, 0, SEEK_SET);

    file_content = (char *)calloc(length + 1, sizeof(char));
    if (!file_content)
        return (NULL);
    
    fread(file_content, sizeof(char), length, file);

    fclose(file);
    return (file_content);
}