CC=gcc
CFLAGS=-I/usr/include 
CFLAGS=-Wall
LDFLAGS=-L/usr/lib/ -lgmp
OBJ = Mersenne.o 

%.o: %.c $(DEPS)
	$(CC) -c -o $@ $< $(CFLAGS)

Mersenne: $(OBJ)
	$(CC) -o $@ $^ $(LDFLAGS) 
	
clean:
	rm -f Mersenne

.PHONY: clean test
