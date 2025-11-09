CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -Werror


all: s21_cat

s21_cat:
	$(CC) $(CFLAGS) s21_cat.c -o s21_cat

test: 
	bash test_cat.sh

rebuld: clean all

clean:
	rm -f s21_cat

.PHONY: all clean rebuld
