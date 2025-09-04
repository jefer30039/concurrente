CC = gcc
CFLAGS = -O2 -Wall -Wextra -std=c11
LDFLAGS = -pthread

INCLUDES = -Iinclude
SRC = src/main.c src/queue.c src/simulation.c
OBJ = $(SRC:.c=.o)
TARGET = airport_sim

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $(OBJ) $(LDFLAGS)

src/%.o: src/%.c
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	rm -f $(OBJ) $(TARGET)

run: $(TARGET)
	./$(TARGET) 100 6 42

.PHONY: all clean run
