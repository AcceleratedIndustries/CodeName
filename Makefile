CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -O2
TARGET = codename
SRC = codename.c
PREFIX = /usr/local

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC)

clean:
	rm -f $(TARGET)

install: $(TARGET)
	install -m 755 $(TARGET) $(PREFIX)/bin/

.PHONY: all clean install
