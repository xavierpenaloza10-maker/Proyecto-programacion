@echo off
gcc -Wall -Wextra -g -Ilibrerias codigo/*.c -o farmacia.exe
if %errorlevel% neq 0 (
    echo Error de compilacion.
    pause
    exit /b %errorlevel%
)
echo Compilacion exitosa. Ejecutando...
farmacia.exe