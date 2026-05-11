CC = gcc
CFLAGS = -Wall -O2
LDFLAGS = -lm

TARGET = tanker_detector
SRCS = main.c lodepng.c

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRCS) $(LDFLAGS)

clean:
	rm -f $(TARGET) *.png
