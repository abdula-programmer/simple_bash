#include "s21_cat.h"

#include <ctype.h>
#include <stdio.h>
#include <string.h>

int main(int argc, char* argv[]) {
  struct Flags flags = {0};
  int has_file = 0;

  for (int i = 1; i < argc; i++) {
    if (argv[i][0] == '-') {
      choose_flags(argv[i], &flags);
    } else {
      has_file = 1;
      FILE* fp = fopen(argv[i], "r");
      if (!fp) {
        perror(argv[i]);
        continue;
      }
      process_file(fp, &flags);
      fclose(fp);
    }
  }

  if (!has_file) {
    process_file(stdin, &flags);
  }

  return 0;
}

void print_usage() {
  printf(
      "Usage: s21_cat [-benstETv] [--number] [--number-nonblank] "
      "[--squeeze-blank] [file...]\n");
}

void print_char(int c, struct Flags* flags) {
  if (flags->show_tabs && c == '\t') {
    printf("^I");
    return;
  }

  if (flags->show_nonprint) {
    // Обработка символов с высоким битом (128-255)
    if (c > 127) {
      printf("M-");
      c &= 127;
    }

    if (c < 32 && c != '\t' && c != '\n') {
      printf("^%c", c + 64);
    } else if (c == 127) {
      printf("^?");
    } else {
      putchar(c);
    }
  } else {
    putchar(c);
  }
}

void process_file(FILE* fp, struct Flags* flags) {
  int c;
  int prev = '\n';
  long line_number = 1;
  int blank_seq = 0;

  while ((c = fgetc(fp)) != EOF) {
    int is_new_line = (prev == '\n');
    int is_blank_line = (c == '\n');

    // --- 1. Сжатие пустых строк (-s) ---
    if (flags->squeeze_blank && is_new_line && is_blank_line) {
      blank_seq++;
      if (blank_seq > 1) {
        prev = c;
        continue;
      }
    } else {
      blank_seq = 0;
    }

    // --- 2. НОВАЯ СТРОКА: печатаем отступ + номер ---
    if (is_new_line) {
      int print_num = 0;

      if (flags->number_nonblank) {
        print_num = !is_blank_line;  // -b
      } else if (flags->number_all) {
        print_num = 1;  // -n
      }

      if (print_num) {
        printf("%6ld\t", line_number++);
      } else if ((flags->number_all || flags->number_nonblank) &&
                 flags->show_ends) {
        printf("      \t");  // 8 пробелов — выравнивание!
      }
    }

    // --- 3. Печать символа ---
    if (c == '\n') {
      if (flags->show_ends) printf("$");
      putchar('\n');
    } else {
      print_char(c, flags);
    }
    prev = c;
  }
}

void choose_flags(char* argv, struct Flags* flags) {
  if (strcmp(argv, "--number-nonblank") == 0) {
    flags->number_nonblank = 1;
    flags->number_all = 0;  // -b отключает -n
  } else if (strcmp(argv, "--number") == 0) {
    if (!flags->number_nonblank) flags->number_all = 1;
  } else if (strcmp(argv, "--squeeze-blank") == 0) {
    flags->squeeze_blank = 1;
  }

  for (int j = 1; argv[j]; j++) {
    switch (argv[j]) {
      case 'b':
        flags->number_nonblank = 1;
        flags->number_all = 0;  // -b отключает -n
        break;
      case 'e':
        flags->show_nonprint = 1;
        flags->show_ends = 1;
        break;
      case 'E':
        flags->show_ends = 1;
        break;
      case 'n':
        if (!flags->number_nonblank) flags->number_all = 1;
        break;
      case 's':
        flags->squeeze_blank = 1;
        break;
      case 't':
        flags->show_nonprint = 1;
        flags->show_tabs = 1;
        break;
      case 'T':
        flags->show_tabs = 1;
        break;
      case 'v':
        flags->show_nonprint = 1;
        break;
      default:
        print_usage();
    }
  }
}