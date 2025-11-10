#include "s21_grep.h"

#include <ctype.h>
#include <regex.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char** argv) {
  struct FLAGS flag = {0};
  char files[100][32];

  for (int i = 1; i < argc; i++) {
    if (argv[i][0] == '-') {
      if (strcmp(argv[i], "-e") == 0 && i + 1 < argc) {
        strcpy(flag.patterns[flag.num_patterns++], argv[++i]);
        flag.e_flag = 1;
      } else if (strcmp(argv[i], "-f") == 0 && i + 1 < argc) {
        file_patterns(argv[++i], &flag);
      } else {
        choose_flags(argv[i], &flag);
      }
    } else if (!flag.e_flag && flag.num_patterns == 0) {
      strcpy(flag.patterns[flag.num_patterns++], argv[i]);
    } else {
      strcpy(files[flag.num_files++], argv[i]);
    }
  }

  int is_more_two_files = flag.num_files > 1;

  if (flag.num_files == 0 && flag.num_patterns > 1) {
    strcpy(files[0], flag.patterns[0]);
    strcpy(flag.patterns[0], flag.patterns[1]);
    flag.patterns[1][0] = '\0';
    flag.num_files = 1;
  }

  for (int i = 0; i < flag.num_files; i++) {
    FILE* fp = fopen(files[i], "r");
    if (!fp) {
      if (!flag.report_error) perror(files[i]);
      continue;
    }
    process_file(files[i], fp, &flag, is_more_two_files);
    fclose(fp);
  }

  return 0;
}

void choose_flags(char* argv, struct FLAGS* flag) {
  for (int i = 1; argv[i]; i++) {
    switch (argv[i]) {
      case 'i':
        flag->ignore_register = 1;
        break;
      case 'v':
        flag->invert_search = 1;
        break;
      case 'c':
        flag->count_lines = 1;
        break;
      case 'l':
        flag->files_with_matches = 1;
        break;
      case 'n':
        flag->line_number = 1;
        break;
      case 's':
        flag->report_error = 1;
        break;
      case 'h':
        flag->without_name = 1;
        break;
      default:
        flag->pattern = 1;
        break;
    }
  }
}

void process_file(char* file_name, FILE* file, struct FLAGS* flag,
                  int is_more_two_files) {
  char line[1024];
  int line_number = 0;
  int match_count = 0;
  int matched = 0;

  while (fgets(line, sizeof(line), file)) {
    line_number++;
    int is_match = 0;

    line[strcspn(line, "\n")] = '\0';

    for (int i = 0; i < flag->num_patterns; i++) {
      if (match_pattern(line, flag->patterns[i], flag->ignore_register)) {
        is_match = 1;
        break;
      }
    }

    if (flag->invert_search) is_match = !is_match;

    if (is_match) {
      matched = 1;
      match_count++;

      if (!flag->files_with_matches && !flag->count_lines) {
        if (is_more_two_files && !flag->without_name) printf("%s:", file_name);

        if (flag->line_number) printf("%d:", line_number);

        printf("%s", line);

        if (line[strlen(line) - 1] != '\n') printf("\n");
      }
    }
  }

  if (flag->num_files > 1 && flag->count_lines && flag->files_with_matches &&
      !flag->without_name) {
    printf("%s:", file_name);
  }

  if (flag->count_lines && flag->files_with_matches) printf("%d\n", matched);

  if (flag->files_with_matches && matched) printf("%s\n", file_name);

  if (flag->count_lines && !flag->files_with_matches) {
    if (is_more_two_files && !flag->without_name) printf("%s:", file_name);
    printf("%d\n", match_count);
  }
}

int match_pattern(char* line, char* pattern, int ignore_case) {
  regex_t regex;
  int flags = REG_EXTENDED | REG_NOSUB;
  if (ignore_case) flags |= REG_ICASE;

  if (regcomp(&regex, pattern, flags) != 0) return 0;
  int res = regexec(&regex, line, 0, NULL, 0) == 0;
  regfree(&regex);
  return res;
}

void file_patterns(char* file_name, struct FLAGS* flag) {
  FILE* file = fopen(file_name, "r");
  if (!file) {
    if (!flag->report_error) perror(file_name);
    return;
  }
  char line[256];
  while (fgets(line, sizeof(line), file)) {
    line[strcspn(line, "\n")] = 0;

    if (flag->num_patterns < 100) {
      strcpy(flag->patterns[flag->num_patterns++], line);
    }
  }
  fclose(file);
}