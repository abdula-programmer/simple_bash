#!/bin/bash

# Цвета для вывода
RED='\033[1;31m'
GREEN='\033[32m'
YELLOW='\033[33m'
RESET='\033[0m'

# Файлы для тестов
TEST_FILE="test_input.txt"
S21_GREP="./s21_grep"

# Проверяем, что бинарь собран
if [ ! -x "$S21_GREP" ]; then
  echo -e "${YELLOW}⚠️  Компиляция...${RESET}"
  gcc -Wall -Wextra -std=c11 -Werror s21_grep.c -o s21_grep
  if [ $? -ne 0 ]; then
    echo -e "${RED}Ошибка компиляции.${RESET}"
    exit 1
  fi
fi

# Создаём тестовый файл
cat > "$TEST_FILE" << EOF
Hello world
HELLO WORLD
hello grep test
test line pattern
pattern123
no match here
EOF

# Массив тестов с комбинациями флагов
declare -a tests=(
  "hello $TEST_FILE"
  "-i hello $TEST_FILE"
  "-v hello $TEST_FILE"
  "-c pattern $TEST_FILE"
  "-l pattern $TEST_FILE"
  "-n hello $TEST_FILE"
  "-e hello -e pattern $TEST_FILE"
  "-i -n -e hello -e pattern $TEST_FILE"
  "-i -v hello $TEST_FILE"
  "-v -c pattern $TEST_FILE"
  "-v -l pattern $TEST_FILE"
  "-i -n -v hello $TEST_FILE"
  "-e world -e pattern -n $TEST_FILE"
  "-i -e HELLO -e pattern -n $TEST_FILE"
  "-i -v -e HELLO -e pattern $TEST_FILE"
)

# Запускаем тесты
echo -e "\n${YELLOW}=== Тестирование s21_grep ===${RESET}"

for test in "${tests[@]}"; do
  echo -e "\n${YELLOW}Тест:${RESET} grep $test"

  # GNU grep
  grep $test > grep_res.txt 2>/dev/null
  # Наш grep
  $S21_GREP $test > s21_res.txt 2>/dev/null

  if diff -u grep_res.txt s21_res.txt > diff.txt; then
    echo -e "${GREEN}✅ Совпадает${RESET}"
  else
    echo -e "${RED}❌ Различия${RESET}"
    cat diff.txt
  fi
done

# Очистка
rm -f grep_res.txt s21_res.txt diff.txt "$TEST_FILE"