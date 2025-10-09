# Compilatore
CC = gcc

# Nome del programma
TARGET = sezione_aurea

# File sorgente
SRC = sezione_aurea.c

# Librerie installate con Homebrew
MPFR_DIR = /opt/homebrew/opt/mpfr
GMP_DIR  = /opt/homebrew/opt/gmp

# Opzioni di compilazione
CFLAGS  = -Wall -O2 -I$(MPFR_DIR)/include -I$(GMP_DIR)/include
LDFLAGS = -L$(MPFR_DIR)/lib -L$(GMP_DIR)/lib -lmpfr -lgmp

# Regola principale
all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC) $(LDFLAGS)

# Pulisce i file compilati
clean:
	rm -f $(TARGET) *.o

# Ricompila da zero
rebuild: clean all
