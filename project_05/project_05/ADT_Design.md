# ADT Design: Dictionary and Hash Table

## Purpose

The dictionary ADT solves a very common problem: keep a set of (key, value)
pairs around so that you can look something up by the key and either add it,
update it, or read it back. For this project the keys are words from a text
file and the values are how many times each word has shown up so far.

A hash table is a good fit for word frequency counting because the work we
do most often is "have I seen this word before, and if so where is it?".
With a hash table that lookup is on average constant time. We dont have to
keep the data in any sorted order and we dont have to compare against every
other word that has been stored. We just hash the word and jump straight to
the bucket. Compared to something like a BST (where every lookup costs
O(log n) comparisons) or a plain unsorted list (where every lookup costs
O(n) comparisons) the hash table is much closer to "free" lookups, which is
what we want when we are going to do this 157,000 times.

## Logical Data Model

At the abstract level the dictionary is a set of (key, value) pairs where
each key is unique. You can think of it as something like:

    { "the" -> 12966, "of" -> 5631, "lambda" -> 41, ... }

The dictionary does not promise any ordering. If you ask for the keys back
you might get them in any order. The only invariant is that every key shows
up at most once.

For this project the keys are strings (lower-cased words with no
punctuation) and the values are ints (how many times that word has been
inserted). The value never goes down, only up.

## Operations

These are the operations the dictionary supports. The behavior here is the
ADT-level promise; how it is actually done in memory is the job of the
HashTable class.

- insert(key)
  - Pre-condition: key is a valid key (a non-empty string for our use).
  - Post-condition: if the key was not in the dictionary, it is now,
    associated with the value 1. If the key was already in the dictionary
    its value is increased by 1. Total entries goes up by 1 only when a
    new key was added.

- find(key) -> value
  - Pre-condition: none. find can be called on any key.
  - Post-condition: returns the value stored for that key, or 0 if the
    key is not in the dictionary. The dictionary itself is unchanged.

- getLoadFactor() -> double
  - Returns totalEntries / tableSize. This is a measure of how full the
    table is overall, including empty buckets.

- getLongestChain() -> int
  - Returns the size of the largest bucket. Tells you the worst case
    number of comparisons a lookup might do.

- getShortestChain() -> int
  - Returns the size of the smallest non-empty bucket.

- getAverageChainLength() -> double
  - Returns the average size of the non-empty buckets only. Together
    with the longest chain this tells you how lopsided the distribution
    is.

## Hash Functions at the ADT Level

A hash function is the thing that lets the dictionary know where to look.
At the ADT level it is a black box that takes a key and gives back a bucket
index in [0, tableSize). The dictionary doesnt care how the hash is
computed, only that the same key always produces the same index, and that
different keys ideally produce different indexes.

Without a hash function the dictionary would have to scan every bucket on
every lookup, which is exactly what we are trying to avoid. The hash
function is what turns "find this key" from "search the whole table" into
"jump straight to the right bucket". That is the whole reason a hash table
can give average O(1) lookup. Two different hash functions on the same
data can still both be "correct" (they always send the same word to the
same bucket), but one of them can spread the words much more evenly than
the other, and that is what determines whether the dictionary really
behaves like O(1) or starts to drift toward O(n).
