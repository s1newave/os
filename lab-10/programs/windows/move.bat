@echo off
set /p dir=Введите имя каталога: 
mkdir "%dir%"
for %%f in (*.txt) do (mkdir "%dir%\%%~nf" & move "%%f" "%dir%\%%~nf")
