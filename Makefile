SRCS = $(wildcard *.c)

all :
	gcc $(SRCS) -Iinclude -lglfw -ldl -lm -O3 -o appz

debug :
	gcc $(SRCS) -Iinclude -lglfw -ldl -lm -g -DDEBUG=1 -o appz
