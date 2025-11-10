#ifndef S21_GREP_H
#define S21_GREP_H

#include <stdio.h>

#define COLOR_RED "\033[31m"
#define COLOR_RESET "\033[0m"

struct FLAGS {
  int ignore_register;
  int invert_search;
  int count_lines;
  int files_with_matches;
  int line_number;
  int without_name;
  int e_flag;
  int pattern;
  int report_error;
  int file_patterns;
  int num_files;

  char patterns[100][256];
  int num_patterns;
};

void choose_flags(char* argv, struct FLAGS* flag);
void process_file(char* file_name, FILE* file, struct FLAGS* flag,
                  int is_more_two_files);
int match_pattern(char* line, char* pattern, int ignore_case);
void file_patterns(char* file_name, struct FLAGS* flag);

#endif