# Project 5: Word Frequency Analyzer
**Author:** Naman Sharma
**Course:** CS 302 - Data Structures
**Date:** Spring 2026

---

## Build Instructions

```bash
make        # Build the executable
make run    # Build and run
make clean  # Remove compiled files
make debug  # Rebuild with sanitizers for debugging
```

The driver expects to be run from the project root so it can find
`texts/sicp.txt`.

---

## Sample Output

```
============================================
  Section 0: Hash Function Verification
============================================
modHash("hello",    19997) = 532    [PASS]
modHash("world",    19997) = 552    [PASS]
modHash("hash",     19997) = 420    [PASS]
modHash("computer", 19997) = 879    [PASS]
modHash("turing",   19997) = 665    [PASS]
modHash("lambda",   19997) = 609    [PASS]

hornerHash("hello",    19997) = 17196  [PASS]
hornerHash("world",    19997) = 15800  [PASS]
hornerHash("hash",     19997) = 15627  [PASS]
hornerHash("computer", 19997) = 4639   [PASS]
hornerHash("turing",   19997) = 9021   [PASS]
hornerHash("lambda",   19997) = 12240  [PASS]

All hash function tests passed.

============================================
  Section A: Mod-Based Hash Analysis
============================================

Text file:          texts/sicp.txt
Table size:         19997
Total unique words: 7515  (distinct keys in the table)
Total word count:   156943  (every word including repeats; much larger than unique)
Load factor:        0.3758
Longest chain:      33
Shortest chain:     1
Average chain:      5.9548

--- Top 20 Words by Frequency ---
the                         12966
of                          5631
a                           4802
...

============================================
  Section B: Horner Hash Analysis
============================================

Text file:          texts/sicp.txt
Table size:         19997
Total unique words: 7515  (distinct keys in the table)
Total word count:   156943  (every word including repeats; much larger than unique)
Load factor:        0.3758
Longest chain:      5
Shortest chain:     1
Average chain:      1.2026
```

The full diagnostic numbers and analysis are in `Design_Decisions.md`.

---

## Known Issues

Everything works as expected:

- All twelve Section 0 verification checks pass.
- The full SICP text loads and analyzes successfully under both hash
  functions.
- Top word is "the" at 12,966 occurrences.
- Load factor lands at 0.3758 (matches the expected ~0.38).
- hornerHash longest chain is 5 (well under the 10 the spec mentions).
- modHash longest chain is 33, which is the expected pattern given its
  weakness with anagrams and equal-sum collisions.
- No warnings under `-Wall -Wextra -pedantic`.
- `make debug` (AddressSanitizer + UBSan) runs clean with no errors.
