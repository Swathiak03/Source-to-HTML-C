#ifndef HEADER_H
#define HEADER_H

#include <stdio.h>
#include <ctype.h>
#include <string.h>

//Check whether a word is a C keyword
int is_keyword(const char *word);

//Check whether a character is a symbol
int is_symbol(char ch);

//Check whether a character is an operator
int is_operator_char(char ch);

//Read input file, identify tokens and write them to output file
void tokenize(FILE *fp, FILE *out);

//Write the starting HTML tags to the output file
void html_begin(FILE *fp);

//Write the ending HTML tags to the output file
void html_end(FILE *fp);

#endif