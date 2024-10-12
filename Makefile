# Makefile for SDL2 project

# Compiler
CC = gcc

# Compiler flags
CFLAGS = -Wall -IC:\MinGW\include\SDL2

# Linker flags
LDFLAGS = -LC:\MinGW\lib -lSDL2main -lSDL2

# Source files
SRC = main.c

# Output executable
OUT = my_program

# Build rule
all: $(OUT)

$(OUT): $(SRC)
	$(CC) $(SRC) -o $(OUT) $(CFLAGS) $(LDFLAGS)

# Clean rule
clean:
	rm -f $(OUT)

.PHONY: all clean
