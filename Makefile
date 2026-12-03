# Commande de lancement
COMMANDE	= gcc -Wall -Wextra -O0 -pthread -o $@ $<

# Partie 1
PART1_SRCS  = src/part1/philosophes.c \
              src/part1/producer_consumer.c \
              src/part1/reader_writer.c
PART1_BINS  = $(PART1_SRCS:.c=)

# Partie 2 TAS
TAS_SRCS    = src/part2/tas/philosophes_tas.c \
              src/part2/tas/producer_consumer_tas.c \
              src/part2/tas/reader_writer_tas.c
TAS_BINS    = $(TAS_SRCS:.c=)

# Partie 2 TATAS
TATAS_SRCS  = src/part2/tatas/philosophes_tatas.c \
              src/part2/tatas/producer_consumer_tatas.c \
              src/part2/tatas/reader_writer_tatas.c
TATAS_BINS  = $(TATAS_SRCS:.c=)

# Comparaison des verrous
COMPARE_BIN = src/part2/compare_lock
COMPARE_TATAS_BIN = src/part2/compare_lock_tatas

# Tous les exécutables à construire
ALL_BINS = $(PART1_BINS) $(TAS_BINS) $(TATAS_BINS) \
           $(COMPARE_BIN) $(COMPARE_TATAS_BIN)

.PHONY: all clean test

# Compilation
all: $(ALL_BINS)

$(PART1_BINS): %: %.c
	$(COMMANDE)

$(TATAS_BINS): %: %.c src/part2/tatas/tatas.h src/part2/tatas/sem_tatas.h
	$(COMMANDE)

$(TAS_BINS): %: %.c src/part2/tas/tas.h src/part2/tas/sem_tas.h
	$(COMMANDE)

$(COMPARE_BIN): src/part2/compare_lock.c src/part2/tas/tas.h
	$(COMMANDE)

$(COMPARE_TATAS_BIN): src/part2/compare_lock.c src/part2/tatas/tatas.h src/part2/tas/tas.h
	$(COMMANDE) -DUSE_TATAS

# Tests de performance
test: all
	./src/part1/benchmark_part1.sh
	bash ./src/part2/tas/benchmark_tas.sh
	bash ./src/part2/tatas/benchmark_tatas.sh
	bash ./src/part2/benchmark_compare_lock.sh

# Supprime les exécutables compilés et les résultats des tests
clean:
	rm -f $(ALL_BINS)
	rm -rf results