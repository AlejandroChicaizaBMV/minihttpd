CC = gcc

CFLAGS = -Wall -Wextra -g

SRC = src/main.c \
			src/server.c\
			src/http.c \
			src/files.c \
			src/mime.c

TARGET = minihttpd

all:
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)
run: all
	./$(TARGET)
clean:
	rm -f $(TARGET)
