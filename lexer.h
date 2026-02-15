#ifndef LEXER_H
#define LEXER_H

#include<stdio.h>
void process_word(FILE *in,FILE *out,int first_char);
void process_char(int c,FILE *in,FILE *out);

#endif