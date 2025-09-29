@echo off
echo Compilando projeto...

if not exist obj mkdir obj
if not exist bin mkdir bin

echo Compilando Objeto.cpp...
g++ -std=c++11 -Wall -Wextra -O2 -Iinclude -c src/Objeto.cpp -o obj/Objeto.o
if %errorlevel% neq 0 goto error

echo Compilando Cena.cpp...
g++ -std=c++11 -Wall -Wextra -O2 -Iinclude -c src/Cena.cpp -o obj/Cena.o
if %errorlevel% neq 0 goto error

echo Compilando main.cpp...
g++ -std=c++11 -Wall -Wextra -O2 -Iinclude -c src/main.cpp -o obj/main.o
if %errorlevel% neq 0 goto error

echo Linkando...
g++ obj/Objeto.o obj/Cena.o obj/main.o -o bin/tp1.out
if %errorlevel% neq 0 goto error

echo Compilacao concluida com sucesso!
echo Executavel criado em: bin/tp1.out
goto end

:error
echo Erro na compilacao!
exit /b 1

:end