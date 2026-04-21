CC=gcc
CFLAGS=-O2 -Wall

SRC=src/main.c src/dhcp.c

all: dhcp-parser

dhcp-parser: $(SRC)
	$(CC) $(CFLAGS) -o dhcp-parser $(SRC)

clean:
	rm -f dhcp-parser
