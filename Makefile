CC		= gcc
CFLAGS	= -Wall -Wextra -O0 -pthread

# --- Part 1 ---
PART1_DIR   = src/part1
PART1_SRCS  = $(PART1_DIR)/philosophes.c \
              $(PART1_DIR)/producer_consumer.c \
              $(PART1_DIR)/reader_writer.c
PART1_BINS  = $(PART1_SRCS:.c=)

# --- Part 2 / tatas ---
TATAS_DIR   = src/part2/tatas
TATAS_SRCS  = $(TATAS_DIR)/philosophes_tatas.c \
              $(TATAS_DIR)/producer_consumer_tatas.c \
              $(TATAS_DIR)/reader_writer_tatas.c
TATAS_BINS  = $(TATAS_SRCS:.c=)

# --- Part 2 / tas ---
TAS_DIR     = src/part2/tas
TAS_SRCS    = $(TAS_DIR)/philosophes_tas.c \
              $(TAS_DIR)/producer_consumer_tas.c \
              $(TAS_DIR)/reader_writer_tas.c
TAS_BINS    = $(TAS_SRCS:.c=)

# --- Compare ---
COMPARE_BIN = src/part2/compare_lock
COMPARE_TATAS_BIN = src/part2/compare_lock_tatas

ALL_BINS = $(PART1_BINS) $(TAS_BINS) $(TATAS_BINS) \
           $(COMPARE_BIN) $(COMPARE_TATAS_BIN)

.PHONY: all clean test

all: $(ALL_BINS)

# Generic rule: compile each .c into an executable in the same directory
$(PART1_BINS): %: %.c
	$(CC) $(CFLAGS) -o $@ $<

$(TATAS_BINS): %: %.c $(TATAS_DIR)/tatas.h $(TATAS_DIR)/sem_tatas.h
	$(CC) $(CFLAGS) -o $@ $<

$(TAS_BINS): %: %.c $(TAS_DIR)/tas.h $(TAS_DIR)/sem_tas.h
	$(CC) $(CFLAGS) -o $@ $<

$(COMPARE_BIN): src/part2/compare_lock.c $(TAS_DIR)/tas.h
	$(CC) $(CFLAGS) -o $@ $<

$(COMPARE_TATAS_BIN): src/part2/compare_lock.c $(TATAS_DIR)/tatas.h $(TAS_DIR)/tas.h
	$(CC) $(CFLAGS) -DUSE_TATAS -o $@ $<

# --- Benchmarks ---
test: all
	./$(PART1_DIR)/benchmark_part1.sh
	bash ./$(TAS_DIR)/benchmark_tas.sh
	bash ./$(TATAS_DIR)/benchmark_tatas.sh
	bash ./src/part2/benchmark_compare_lock.sh

clean:
	rm -f $(ALL_BINS)
	rm -rf results