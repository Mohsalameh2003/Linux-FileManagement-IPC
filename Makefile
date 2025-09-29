# Executables
TARGETS = main Inspector1 Inspector2 Inspector3 openGL

# Source files
SRC_main = main.c File_Calculator.c File_Generator.c File_Mover.c IPC_Utils.c
SRC_inspector1 = Inspector1.c
SRC_inspector2 = Inspector2.c
SRC_inspector3 = Inspector3.c
SRC_openGL = openGL.c

# Header files (optional)
HEADERS = Constant.h openGL.h config.h


# Compiler and flags
CC = gcc
CFLAGS = -Wall -g

# Rules
all: $(TARGETS)

main: $(SRC_main)
	$(CC) $(CFLAGS) -o main $(SRC_main)

Inspector1: $(SRC_inspector1)
	$(CC) $(CFLAGS) -o Inspector1 $(SRC_inspector1)

Inspector2: $(SRC_inspector2)
	$(CC) $(CFLAGS) -o Inspector2 $(SRC_inspector2)

Inspector3: $(SRC_inspector3)
	$(CC) $(CFLAGS) -o Inspector3 $(SRC_inspector3)

openGL: $(SRC_openGL)
	$(CC) $(CFLAGS) -o openGL $(SRC_openGL) -lGL -lGLU -lglut -lm

clean:
	rm -f $(TARGETS)
