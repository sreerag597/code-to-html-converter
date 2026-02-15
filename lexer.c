#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include "lexer.h"
#include "util.h"

int func_call_parenthesis = 0; //to track in fn call or not, declared globally

const char *keywords[] = {
    "auto","break","case","char","const","continue","default","do","double",
    "else","enum","extern","float","for","goto","if","inline","int","long",
    "register","restrict","short","signed","sizeof","static","struct",
    "switch","typedef","union","unsigned","void","volatile","while",
    NULL}; //list of keywords, null is a ptr constant

int is_keyword(const char *word) { //to check word is in keyword list
    for (int i = 0; keywords[i]; i++)
        if (strcmp(word, keywords[i]) == 0)
            return 1;
    return 0;
}

int look(FILE *in) { //to look at next char without moving file pos
    int c = fgetc(in);
    if (c != EOF) 
    ungetc(c, in);
    return c;
}

void process_word(FILE *in, FILE *out, int first_char)
{
    char word[256];
    int index = 0, c;

    word[index++] = first_char; //each char added to word

    while ((c = look(in)) != EOF && (isalnum(c) || c == '_')) { //consumes when char belongs to word
        fgetc(in);
        word[index++] = c;
    }

    word[index] = '\0';

    // return must be PURPLE 
    if (strcmp(word, "return") == 0) {
        fprintf(out, "<span class='preprocessor'>return</span>"); //wrap it in preprocessor
        return;
    }

    // keyword (blue) 
    if (is_keyword(word)) {
        fprintf(out, "<span class='keyword'>%s</span>", word); //make keyword blue
        return;
    }

    // FUNCTION CALL
    int nxt = look(in);
    if (nxt == '(' && strcmp(word, "main") != 0) {

        fprintf(out, "<span class='function'>%s</span>", word); //to set parenthesis purple other than main

        /* opening parenthesis = PURPLE */
        fgetc(in);
        fprintf(out, "<span class='funsymbol'>(</span>");
        func_call_parenthesis = 1;   // Start function call making ) also purple

        return;
    }

    // main() gets dark yellow parentheses
    if (strcmp(word, "main") == 0 && nxt == '(') {
        fprintf(out, "<span class='function'>main</span>");
        fgetc(in);
        fprintf(out, "<span class='symbol'>(</span>");
        return;
    }

    // normal identifier
    fprintf(out, "%s", word);
}

void process_char(int c, FILE *in, FILE *out)
{
    int next;

    // PREPROCESSOR #include
    if (c == '#') {
        fprintf(out, "<span class='preprocessor'>#");
        while ((c = fgetc(in)) != EOF) {

            if (c == '<') { //to check stdio.h
                fprintf(out, "</span><span class='headerfile'>&lt;"); //lt is less than in html
                while ((c = fgetc(in)) != EOF && c != '>')
                    escape_html(c, out);
                fprintf(out, "&gt;</span>"); //gt is greater than in html
                break;
            }

            if (c == '\n') {
                fprintf(out, "</span>\n");
                return;
            }

            escape_html(c, out);
        }
        return;
    }

    // NUMBERS 
    if (isdigit(c)) {
        fprintf(out, "<span class='number'>%c", c);
        while (isdigit(look(in))) { //checks for series of digits
            c = fgetc(in);
            fprintf(out, "%c", c);
        }
        fprintf(out, "</span>");
        return;
    }

    // COMMENTS 
    if (c == '/') {
        next = look(in);

        if (next == '/') { //to check if single cmnt //
            fgetc(in);
            fprintf(out, "<span class='comment'>//");
            while ((c = fgetc(in)) != EOF && c != '\n')
                escape_html(c,out);
            fprintf(out,"</span>\n");
            return;
        }

        if (next == '*') { //multiline cmnt
            fgetc(in);
            fprintf(out,"<span class='comment'>/*");
            while ((c = fgetc(in)) != EOF) {
                if (c=='*' && look(in)== '/') {
                    fgetc(in);
                    fprintf(out,"*/</span>");
                    return;
                }
                escape_html(c,out);
            }
            return;
        }

        escape_html(c,out);
        return;
    }

    // STRINGS 
    if (c == '"') {
        fprintf(out,"<span class='string'>\"");

        while ((c = fgetc(in)) != EOF && c != '"') { //reads untill it reaches "

            // format specifier %d 
            if (c == '%') {
                int sp = fgetc(in);
                if (sp!='\0' && strchr("difcsuxX", sp)) { //format specifiers %d,%f....to give dfrnt clrs
                    fprintf(out,"<span class='format'>%%%c</span>", sp);
                    continue;
                } else {
                    escape_html(c,out); //escape 
                    escape_html(sp,out);
                    continue;
                }
            }

            // \n must be DARK YELLOW
            if (c == '\\') {
                fprintf(out, "</span><span class='symbol'>\\</span>");
                c = fgetc(in);
                if (c != EOF)
                    fprintf(out, "<span class='symbol'>%c</span>", c);

                fprintf(out, "<span class='string'>"); //string as orange \n as another clr and " again orange
                continue;
            }

            escape_html(c,out);
        }

        fprintf(out,"\"</span>");
        return;
    }

    /* IDENTIFIER */
    if (isalpha(c) || c=='_') { //starts a word
        process_word(in,out,c);
        return;
    }

    // CLOSING PARENTHESIS 
    if (c == ')') {
        if (func_call_parenthesis == 1) { //to set purple as we encountered printf(
            fprintf(out, "<span class='funsymbol'>)</span>");
            func_call_parenthesis = 0;   // end of function call , reset fn call
            return;
        }

        // normal ) 
        fprintf(out,"<span class='symbol'>)</span>");
        return;
    }

    // OTHER BRACES / PARENTHESES 
    if (c=='(' || c=='{' || c=='}') {
        fprintf(out,"<span class='symbol'>%c</span>",c); // all dark yellow
        return;
    }

    /* DEFAULT */
    escape_html(c,out); //print as normal text
}

