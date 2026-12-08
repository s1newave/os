@echo off
set /p dir=Введите имя каталога: 
mkdir "%dir%"
for %%f in (*.txt) do copy "%%f" "%dir%"
