.PHONY:all clean

# ?= for assigning a value only if the variable is undefined
CROSS_COMPILE ?= 
CC = $(CROSS_COMPILE)gcc
# -g include debugging info, -Wall enables compiler warnings
CFLAGS = -g -Wall

all: writer

# $^ all prerequisites, $@ current target
writer: writer.o
	$(CC) $(CFLAGS) $^ -o $@
# -c Compile without linking 
writer.o: writer.c
	$(CC) $(CFLAGS) -c $^ -o $@

clean: 
	rm -f writer *.o *.elf *.map