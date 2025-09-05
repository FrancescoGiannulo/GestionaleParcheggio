CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -g  # -g enables debugging information

# Oggetti comuni (senza main/test)
OBJS_COMMON = StrutturaDati.o managementVeicoli.o IOfun.o utils.o analisiUscite.o dominioVeicoli.o ricercaFiltrata.o

# Binaries
TARGET = gestionale
TARGET_TEST = gestionale_test

# App objects (no tests)
OBJS_APP = $(OBJS_COMMON) main.o

# Test objects (separate main compiled with RUN_TESTS_AT_START)
OBJS_TEST = $(OBJS_COMMON) main.test.o testing.o

$(TARGET): $(OBJS_APP)
	$(CC) $(CFLAGS) -o $@ $(OBJS_APP)

$(TARGET_TEST): $(OBJS_TEST)
	$(CC) $(CFLAGS) -o $@ $(OBJS_TEST)

# Regole di compilazione
%.o: %.c makefile
	$(CC) $(CFLAGS) -c $< -o $@

# main speciale per i test, compilato con la macro dedicata
main.test.o: main.c makefile
	$(CC) $(CFLAGS) -DRUN_TESTS_AT_START -c $< -o $@

clean:
	rm -f *.o $(TARGET) $(TARGET_TEST)

.PHONY: test run clean

# Esegue i test headless costruendo un binario separato
test: $(TARGET_TEST)
	@echo "Running tests (headless)..."
	printf "7\n" | ./$(TARGET_TEST)

# Alias comodo per eseguire l'app
run: $(TARGET)
	./$(TARGET)
