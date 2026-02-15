#include<stdio.h>
#include "lexer.h"
#include "util.h"

int main(int argc,char *argv[])
{
    if(argc < 2)
    {
        printf("Usage : %s <sourcefile.c>\n",argv[0]);
        return 1;
    }

    FILE *in=fopen(argv[1],"r"); //to open file in read mode 
    if(!in)
    {
        printf("Cannot open file.\n");
        return 1;
    }

    FILE *out=fopen("output.html","w"); //creates html file in write mode
    if(!out)
    {
        printf("Cannot create output.html file.\n");
        return 1;
    }
    print_html_header(out); //it prints html things

    int c;
    while((c=fgetc(in))!=EOF) //reads source file char by char
    {
        process_char(c,in,out); //detects things from lexer.c
    }
    print_html_footer(out); //closes html doc
    fclose(in);
    fclose(out);

    return 0;
}