@echo off
rem Programi derler ve calistirir
cd /d "%~dp0"
gcc -std=c99 -Wall -O2 src\main.c src\ekran.c src\islemler.c src\denetim.c src\tablo.c src\liste.c src\duzeltme.c src\istatistik.c src\guvenlik.c src\rapor.c -o kampus_giris.exe
if errorlevel 1 (
    echo Derleme basarisiz. gcc kurulu mu?
    pause
    exit /b 1
)
kampus_giris.exe
