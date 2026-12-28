# Fitness CSV Analyzer

Filters activity records by target ID, detects duplicate timestamps, handles missing numeric values and calculates totals, average heart rate, and peak step count.

## Features

- Fixed-size array of up to 1,440 records
- CSV parsing and duplicate detection
- Summary calculations and CSV export

## Build and run

**Requirements:** C17 compiler and GNU Make. Run from the repository root:

```sh
cp examples/FitbitData.csv .
make
./fitness-csv-analyzer
```

For a larger synthetic example from the original project, copy `examples/FitbitData.full.csv` to `FitbitData.csv` in place of the small demo file.

## Test

```sh
make test
```

The test target builds the program and runs a small regression or smoke test.

## Notes

The example data is entirely synthetic. This is a simple unquoted CSV parser; it is not a general-purpose CSV library. The program assumes input counts fit in the numeric fields.

Original implementation by Keegan Hosch. Build instructions, tests, example fixtures, and targeted portability and correctness fixes were added during portfolio preparation. Existing source acknowledgments are retained.
