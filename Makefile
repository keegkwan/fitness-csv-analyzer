CFLAGS ?= -std=c17 -Wall -Wextra -O2

.PHONY: all test clean
all: fitness-csv-analyzer

fitness-csv-analyzer: $(wildcard src/*.c) $(wildcard src/*.h src/*.hpp)
	$(CC) $(CFLAGS) $(wildcard src/*.c) -o $@

test: fitness-csv-analyzer
	set -e; tmp=$$(mktemp -d); trap 'rm -rf "$$tmp"' EXIT; cp examples/FitbitData.csv "$$tmp"/; bin="$$(pwd)/fitness-csv-analyzer"; cd "$$tmp"; "$$bin" > /dev/null; grep -q "total steps  50" results.csv; grep -q "average heart rate 75.000000" results.csv; test "$$(grep -c '^SAMPLE01,' results.csv)" = 3

clean:
	rm -f fitness-csv-analyzer
