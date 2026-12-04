#!/bin/bash
file="numbers.txt"

# Генерація 5 випадкових додатних чисел (від 1 до 100) і запис у файл
: > "$file"
for i in {1..5}; do
    echo $(( RANDOM % 100 + 1 )) >> "$file"
done

echo "Generated numbers:"
cat "$file"

# Залишаємо у файлі лише найменше число
min=$(sort -n "$file" | head -n 1)
echo "$min" > "$file"

echo "The smallest number:"
cat "$file"