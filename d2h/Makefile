CC = gcc
CFLAGS = -Wall -gdwarf-5 -std=c99 -m64 -O0
TARGET = d2h 
SRC = d2h.c

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC)

clean:
	rm -f $(TARGET)
