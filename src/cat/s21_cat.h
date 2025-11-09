#ifndef S21_CAT_H
#define S21_CAT_H

#include <stdio.h>

struct Flags {
  int number_all;       // -n
  int number_nonblank;  // -b
  int squeeze_blank;    // -s
  int show_ends;        // -e / -E
  int show_tabs;        // -t / -T
  int show_nonprint;    // -v
};

void print_char(int c, struct Flags* flags);
void process_file(FILE* fp, struct Flags* flags);
void print_usage();
void choose_flags(char* argv, struct Flags* flags);

#endif  // !S21_CAT_H