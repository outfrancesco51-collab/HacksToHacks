@echo off
setlocal
rem HacksToHacks - build Windows locale.
rem Richiede: gcc (MinGW-w64) nel PATH e raylib in raylib\include + raylib\lib
rem (SDK ufficiale raylib-6.2_win64_mingw-w64.zip scompattato in .\raylib).
rem In CI la build avviene in .github\workflows\build.yml / release.yml.

if not exist raylib\include\raylib.h (
    echo [ERRORE] raylib non trovato in raylib\include.
    echo Scarica raylib-6.2_win64_mingw-w64.zip da:
    echo   https://github.com/raysan5/raylib/releases/download/6.2/raylib-6.2_win64_mingw-w64.zip
    echo e scompatta il contenuto in .\raylib ^(devono esistere raylib\include e raylib\lib^).
    if not defined CI pause
    exit /b 1
)

echo Creazione directory bin...
if not exist bin mkdir bin

echo Copia asset e locales...
xcopy /s /i /y locales bin\locales >nul
xcopy /s /i /y assets bin\assets >nul

echo Compilazione in corso...
gcc -O2 -Wall -Isrc -Iraylib/include ^
    src/main.c src/cJSON.c src/tween.c src/city3d.c src/cutscene.c ^
    src/minigame_fingerprint.c src/minigame_wires.c src/minigame_qte.c ^
    src/expansion.c ^
    -o bin/HacksToHacks.exe -Lraylib/lib -lraylib -lgdi32 -lwinmm -lopengl32

if %ERRORLEVEL% neq 0 (
    echo [ERRORE] Compilazione fallita con codice %ERRORLEVEL%.
    if not defined CI pause
    exit /b %ERRORLEVEL%
)

echo Compilazione completata con successo!
echo Eseguibile: bin\HacksToHacks.exe
if not defined CI pause
exit /b 0
