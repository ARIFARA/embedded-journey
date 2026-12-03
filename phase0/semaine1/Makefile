CC      ?= gcc
CFLAGS  := -std=c11 -Wall -Wextra -Werror -fsanitize=undefined \
           -fno-sanitize-recover=undefined -g -O1
LDFLAGS := -fsanitize=undefined

SRCS := bits.c test_bits.c
OBJS := $(SRCS:.c=.o)
BIN  := test_bits

.PHONY: all test clean

all: $(BIN)

$(BIN): $(OBJS)
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)

%.o: %.c bits.h
	$(CC) $(CFLAGS) -c $< -o $@

test: $(BIN)
	./$(BIN)

clean:
	rm -f $(OBJS) $(BIN)
