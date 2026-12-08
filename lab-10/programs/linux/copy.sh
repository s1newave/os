#!/bin/bash
echo "Введите имя каталога:"
read dir
mkdir "$dir"
for f in *.txt; do
    [ -f "$f" ] && cp "$f" "$dir"
done
