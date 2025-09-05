CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -g  # -g enables debugging information

# Oggetti dell'applicazione (senza modulo di test)
OBJS_APP = main.o StrutturaDati.o managementVeicoli.o IOfun.o utils.o analisiUscite.o dominioVeicoli.o ricercaFiltrata.o

TARGET = gestionale

$(TARGET): $(OBJS_APP)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS_APP)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f *.o $(TARGET)

.PHONY: test
test: CFLAGS += -DRUN_TESTS_AT_START
test: $(OBJS_APP) testing.o
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS_APP) testing.o
	@echo "Running tests (headless)..."
	printf "7\n" | ./$(TARGET)
