#include "header.h"

int main(int argc, char *argv[])
{
    FILE *fp;
    FILE *fd;
    char output_file[100];
    char *dot;
    if (argc < 2)
    {
        printf("Usage: ./source2html file.c\n");
        return 1;
    }
    // Open input C file 
    fp = fopen(argv[1], "r");
    if (fp == NULL)
    {
        perror("File error");
        return 1;
    }
    // Create output filename 
    strcpy(output_file, argv[1]);
    dot = strrchr(output_file, '.');
    if (dot != NULL)
        strcpy(dot, ".html");
    else
        strcat(output_file, ".html");
    // Open output HTML file 
    fd = fopen(output_file, "w");
    if (fd == NULL)
    {
        perror("Output file error");
        fclose(fp);
        return 1;
    }

    // Generate HTML 
    html_begin(fd);

    // Convert source code 
    tokenize(fp, fd);

    // Close HTML 
    html_end(fd);

    fclose(fp);
    fclose(fd);

    printf("HTML file generated successfully: %s\n",output_file);

    return 0;
}