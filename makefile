CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -g  # -g enables debugging information

# Oggetti comuni (senza main)
OBJS_COMMON = StrutturaDati.o managementVeicoli.o IOfun.o utils.o analisiUscite.o dominioVeicoli.o ricercaFiltrata.o

# Binaries
TARGET = gestionale

# App objects (include anche testing)
OBJS_APP = $(OBJS_COMMON) testing.o main.o

$(TARGET): $(OBJS_APP)
	$(CC) $(CFLAGS) -o $@ $(OBJS_APP)


# Regole di compilazione
%.o: %.c makefile
	$(CC) $(CFLAGS) -c $< -o $@


clean:
	rm -f *.o $(TARGET)

.PHONY: run clean

# Alias comodo per eseguire l'app
run: $(TARGET)
	./$(TARGET)
