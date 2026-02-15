#ifndef UTIL_H
#define UTIL_H

void escape_html(int c,FILE *out); //converts <,<,& to html
void print_html_header(FILE *out); //writes <html>,<head>,links
void print_html_footer(FILE *out); //writes </html>,</body>..

#endif