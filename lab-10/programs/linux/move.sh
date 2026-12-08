#!/bin/bash
echo "Введите имя каталога:"
read dir
mkdir "$dir"
for f in *.txt; do
    [ -f "$f" ] || continue
    mkdir "$dir/${f%.txt}"
    mv "$f" "$dir/${f%.txt}"
done
