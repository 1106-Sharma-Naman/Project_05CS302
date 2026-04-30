# Design Decisions

## Internal Structure

I used a `std::vector<std::list<HashTableEntry<K, V>>>` for the table.
The outer container is a `std::vector` of size 19997, and each element is
a `std::list` that holds the chain of entries that hashed to that index.

The reason I picked vector for the outer level is that the table size
never changes during the run, and I always want to jump directly to a
bucket index after computing the hash. `std::vector` gives me O(1)
random access by index, which is exactly what hashing needs. A
`std::list` at the outer level would be a bad fit because finding bucket
12345 in a list would mean walking through 12344 nodes first, which
defeats the whole point of hashing.

For the inner chain I picked `std::list`. When a collision happens we
just need to add an entry to the bucket and later walk through the
chain looking for matches. We never index into a chain by position. A
`std::list` makes push_back simple, never has to reallocate (so other
entries dont move around), and gives us cheap insertion. A vector would
also work for the chain since the chains are usually short, but list
matches the "linked list of collisions" picture from the textbook more
naturally and there is no random access I am giving up.

I did not need a custom destructor. `std::vector` and `std::list` both
manage their own memory and `HashTableEntry` only contains a key and a
value (no raw pointers), so when the table goes out of scope everything
is cleaned up automatically. If I had used `new` for nodes myself I
would have had to walk every bucket and delete each node, but I chose
the standard containers exactly so I would not have to.

## Prime Table Size

I used 19997 because it is prime, as the spec recommends.

The reason a prime size matters is that it keeps every bucket reachable.
If the table size shares factors with patterns in the hash output, some
buckets can become unreachable or get hit way more often than others.
With 19997 (prime) the hash values mod the table size cycle through all
the buckets evenly, so every bucket can actually be used.

The anagram example from the spec is a good illustration of why this
matters even more for `modHash`. modHash on "stop", "pots", "tops",
"spot" all add up to the same number (s+t+o+p in any order), so they
will collide no matter what table size we pick. But on top of that, if
the table size were something non-prime like 20000, even non-anagram
words could collide because of patterns in the sums hitting the same
factor. Picking a prime cuts down the avoidable collisions and only
leaves us the unavoidable ones (real anagrams, mostly).

## Finding a Real Collision

Looking at my own modHash output on sicp.txt I found a bucket that
collected three different real words: **"bare", "bear", and "been"**.

These all hash to bucket 410 under modHash. The reason is exactly the
weakness modHash has: it just sums the ASCII values and ignores the
order of the letters.

- "bare" -> b(98) + a(97) + r(114) + e(101) = 410
- "bear" -> b(98) + e(101) + a(97) + r(114) = 410   (same letters as bare, just reordered)
- "been" -> b(98) + e(101) + e(101) + n(110) = 410   (different letters, but the sum just happens to be 410)

modHash collapsed all three into the same chain. "bare" and "bear" are
literally anagrams so this is the textbook anagram problem; "been" is
not an anagram of the other two but it still happens to land on the
same sum, which shows that even non-anagrams can collide once you stop
caring about position.

When I ran the same words through hornerHash they ended up in three
completely different buckets:
- hornerHash("bare") = 16820
- hornerHash("bear") = 153
- hornerHash("been") = 273

Because hornerHash multiplies by 31 between characters, the position of
a letter changes the result, so neither the anagram pair nor the equal-
sum pair end up in the same bucket. This is direct evidence from my own
output that hornerHash is doing something `modHash` cannot do.

## Hash Function Comparison

Both functions were run against the full 156,943-word SICP text.

Diagnostic numbers from my output:

| Statistic            | modHash (Section A) | hornerHash (Section B) |
|----------------------|--------------------:|-----------------------:|
| Total unique words   | 7515                | 7515                   |
| Total word count     | 156943              | 156943                 |
| Load factor          | 0.3758              | 0.3758                 |
| Longest chain        | 33                  | 5                      |
| Shortest chain       | 1                   | 1                      |
| Average chain length | 5.9548              | 1.2026                 |

The total unique words and load factor are the same in both sections,
which makes sense: the input is identical, and load factor only depends
on the count of unique keys and the table size, not on which hash
function placed them. The interesting numbers are the chain stats.

What modHash ignores that hornerHash accounts for is **the position of
each character**. modHash just sums ASCII values, so any two words made
of the same letters (anagrams) hash to the same bucket, and even non-
anagrams whose ASCII totals happen to match also collide. That is what
caused things like "bare", "bear", and "been" to crowd into one
bucket in the previous section. hornerHash multiplies by 31 between
characters, so the same letter contributes a different amount depending
on where it sits in the word. Anagrams almost never line up under
hornerHash, and accidental collisions are much rarer.

The numbers show this clearly. Both functions store 7515 unique words.
hornerHash spreads them across the table so well that the worst bucket
only has 5 words in it and the average non-empty bucket has just 1.20
entries. modHash, by contrast, has buckets with up to 33 words crammed
in and an average of 5.95 entries per non-empty bucket. That ratio
matters: the ratio of longest to average for modHash is about 33 / 5.95
~ 5.5x, while for hornerHash it is 5 / 1.20 ~ 4.2x but at much smaller
absolute numbers.

What this means for lookup performance: in the worst bucket, find()
has to walk the chain until it finds the key (or the end). Under
modHash, hitting the worst bucket means up to 33 string comparisons.
Under hornerHash, hitting the worst bucket means at most 5 string
comparisons. So even though both functions are technically average
O(1), the constant factor in the worst case is about 6x smaller with
hornerHash, and on a real text it is 33 vs 5. That is the difference
between an actual fast lookup and one that is sliding back toward
linear search.

## Interesting Observations

A few things stood out:

- "the" shows up 12,966 times. That is roughly 8.3% of the entire book.
  Once I added in "of", "a", "to", "in", "and", "is" the top six words
  alone make up around 21% of all the words in SICP. English is very
  top-heavy.
- "procedure" is the only "real" content word in the top 20 with 1294
  occurrences, which makes sense for SICP since the whole book is
  basically about procedures and how they work.
- The bottom 20 are all words that show up exactly once, and there are
  a lot of them. Most are typos, glued-together words from formatting
  artifacts (like "abstractionestablishing"), or proper nouns. This is
  Zipf's law in action: a tiny number of words make up most of the
  text and a huge number of words show up just once.
- The fact that load factor and unique-count match exactly between
  the two sections is a nice sanity check. If the numbers had been
  different that would have meant one of the hash functions was
  somehow placing the same word in two different buckets, which would
  be a real bug, not a distribution issue.
