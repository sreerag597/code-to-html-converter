#include <stdio.h>
#include "util.h"

void escape_html(int c, FILE *out)
{
    if (c == '<')
        fprintf(out, "&lt;"); //interpreted as tag
    else if (c == '>')
        fprintf(out, "&gt;"); //closing tag
    else if (c == '&')
        fprintf(out, "&amp;"); //starts entity 
    else 
        fputc(c, out); //print char as normal
}

void print_html_header(FILE *out)
{
    fprintf(out, "<!DOCTYPE html>\n"); //to show this is html file
    fprintf(out, "<html>\n<head>\n");  //to start html file

    // Link external CSS file
    fprintf(out, "<link rel=\"stylesheet\" href=\"style.css\">\n"); // to access cascaded style sheet 

    fprintf(out, "</head>\n<body><pre>\n"); //copy remaining to html file
}

void print_html_footer(FILE *out)
{
    fprintf(out, "</pre></body></html>\n"); //closes all the tags
}
