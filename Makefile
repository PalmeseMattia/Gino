SRCS = $(wildcard *.c)

all :
	gcc $(SRCS) -Iinclude -lglfw -ldl -lm -O3 -o appz

debug :
	gcc $(SRCS) -Iinclude -lglfw -ldl -lm -g -DG_DEBUG=1 -o appz
