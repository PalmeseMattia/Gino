CC = gcc
CFLAGS = -Iinclude -O3
LDFLAGS = -L. -lstb_image -lglfw -ldl -lm

SRCS = $(wildcard *.c)
OBJS = $(SRCS:.c=.o)
TARGET = appz

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(OBJS) $(LDFLAGS) -o $@

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

debug: CFLAGS = -Iinclude -g -DG_DEBUG=1
debug: clean $(TARGET)

clean:
	rm -f $(OBJS) $(TARGET)
