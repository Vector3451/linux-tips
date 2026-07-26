CC      = gcc
CFLAGS  = -Wall -Wextra -Werror -pedantic -O2 -flto
LDFLAGS =
BINARY  = main

SRCS    = main.c display.c
OBJS    = $(SRCS:.c=.o)

.PHONY: all clean

all: $(BINARY)

$(BINARY): $(OBJS)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

clean:
	rm -f $(OBJS) $(BINARY)
