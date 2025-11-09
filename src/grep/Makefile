CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -Werror

all: s21_grep




s21_grep:
	$(CC) $(CFLAGS) s21_grep.c -o s21_grep

test:
	bash test_grep.sh

clean:
	rm -f s21_grep


rebuild: clean all

.PHONY: all clean rebuild
