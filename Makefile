# HacksToHacks - Makefile Windows (MinGW-w64).
# Richiede gcc nel PATH e raylib 6.2 in raylib/include + raylib/lib.
# Su Linux/macOS/web usare CMake: vedi README.md, sezione Build.
CC = gcc
CFLAGS = -O2 -Wall -Isrc -Iraylib/include
LDFLAGS = -Lraylib/lib -lraylib -lgdi32 -lwinmm -lopengl32

SOURCES = src/main.c src/cJSON.c src/tween.c src/city3d.c src/cutscene.c \
          src/minigame_fingerprint.c src/minigame_wires.c src/minigame_qte.c \
          src/expansion.c

all: bin/HacksToHacks.exe

bin/HacksToHacks.exe: $(SOURCES)
	if not exist bin mkdir bin
	xcopy /s /i /y locales bin\locales >nul
	xcopy /s /i /y assets bin\assets >nul
	$(CC) $(CFLAGS) $(SOURCES) -o bin/HacksToHacks.exe $(LDFLAGS)

clean:
	if exist bin rmdir /s /q bin

.PHONY: all clean
