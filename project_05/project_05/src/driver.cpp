// driver.cpp
// CS 302 - Project 5: Word Frequency Analyzer
//
// INSTRUCTIONS:
//   1. Implement Section 0: verify both hash functions against
//      the expected values in project_05.md. Print PASS or FAIL
//      for each. If any FAIL, stop and fix before continuing.
//
//   2. Implement Section A: load texts/sicp.txt into a
//      HashTable using modHash. Print all statistics and the
//      top 20 and bottom 20 words by frequency.
//
//   3. Implement Section B: repeat Section A using hornerHash.
//
//   4. Your output must be clearly labeled. See project_05.md
//      for the required output format.

#include "HashTable.h"
#include "TextParser.h"
#include "hashFunctions.h"
#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <algorithm>

const int TABLE_SIZE = 19997;
const std::string TEXT_FILE = "texts/sicp.txt";

// -------------------------------------------------------
// Utility: prints a labeled section divider
// -------------------------------------------------------
void printSection(const std::string& label)
{
    std::cout << std::endl;
    std::cout << "============================================" << std::endl;
    std::cout << "  " << label << std::endl;
    std::cout << "============================================" << std::endl;
}

// -------------------------------------------------------
// Utility: prints a labeled sub-divider
// -------------------------------------------------------
void printStep(const std::string& label)
{
    std::cout << std::endl << "--- " << label << " ---" << std::endl;
}

// -------------------------------------------------------
// loadText
//   Reads words from the given file and inserts each one
//   into the table. Returns the total number of words
//   processed (including repeats).
// -------------------------------------------------------
int loadText(const std::string& filename,
             HashTable<std::string, int>& table,
             int maxWords = 0)
{
    TextParser parser(filename, maxWords);
    std::string word;
    int count = 0;
    while (parser.nextWord(word))
    {
        table.insert(word);
        count++;
    }
    return count;
}

// -------------------------------------------------------
// checkModHash
//   Runs modHash on a single test word and prints the
//   result with PASS or FAIL. Returns true if the value
//   matches the expected one.
// -------------------------------------------------------
bool checkModHash(const std::string& word, int expected)
{
    int got = modHash(word, TABLE_SIZE);
    bool ok = (got == expected);

    // build the "word", part so the comma sits next to the
    // word and the table size lines up nicely
    std::string label = "\"" + word + "\",";

    std::cout << "modHash(" << std::left << std::setw(11) << label
              << " " << TABLE_SIZE << ") = "
              << std::left << std::setw(7) << got
              << "[" << (ok ? "PASS" : "FAIL") << "]" << std::endl;
    return ok;
}

// -------------------------------------------------------
// checkHornerHash
//   Same idea but for hornerHash.
// -------------------------------------------------------
bool checkHornerHash(const std::string& word, int expected)
{
    int got = hornerHash(word, TABLE_SIZE);
    bool ok = (got == expected);

    std::string label = "\"" + word + "\",";

    std::cout << "hornerHash(" << std::left << std::setw(11) << label
              << " " << TABLE_SIZE << ") = "
              << std::left << std::setw(7) << got
              << "[" << (ok ? "PASS" : "FAIL") << "]" << std::endl;
    return ok;
}

// -------------------------------------------------------
// printStats
//   Prints all the diagnostic numbers for one of the
//   sections (unique words, total words, load factor,
//   chain stats).
// -------------------------------------------------------
void printStats(const HashTable<std::string, int>& table,
                int totalWords)
{
    std::vector<std::pair<std::string, int>> entries = table.getAllEntries();
    int unique = (int)entries.size();

    std::cout << std::endl;
    std::cout << "Text file:          " << TEXT_FILE << std::endl;
    std::cout << "Table size:         " << TABLE_SIZE << std::endl;
    std::cout << "Total unique words: " << unique
              << "  (distinct keys in the table)" << std::endl;
    std::cout << "Total word count:   " << totalWords
              << "  (every word including repeats; much larger than unique)"
              << std::endl;
    std::cout << "Load factor:        " << std::fixed << std::setprecision(4)
              << table.getLoadFactor() << std::endl;
    std::cout << "Longest chain:      " << table.getLongestChain() << std::endl;
    std::cout << "Shortest chain:     " << table.getShortestChain() << std::endl;
    std::cout << "Average chain:      " << std::fixed << std::setprecision(4)
              << table.getAverageChainLength() << std::endl;
}

// -------------------------------------------------------
// sort helpers used for top/bottom lists
// -------------------------------------------------------
bool byCountDesc(const std::pair<std::string, int>& a,
                 const std::pair<std::string, int>& b)
{
    if (a.second != b.second)
    {
        return a.second > b.second;
    }
    // tie -> alphabetical so output is stable
    return a.first < b.first;
}

bool byCountAsc(const std::pair<std::string, int>& a,
                const std::pair<std::string, int>& b)
{
    if (a.second != b.second)
    {
        return a.second < b.second;
    }
    // ties broken alphabetically (per spec)
    return a.first < b.first;
}

// -------------------------------------------------------
// printTopAndBottom
//   Pulls all entries from the table, sorts them, and
//   prints the top 20 and bottom 20 by frequency. Bottom
//   ties are broken alphabetically as the spec requires.
// -------------------------------------------------------
void printTopAndBottom(const HashTable<std::string, int>& table, int n)
{
    std::vector<std::pair<std::string, int>> entries = table.getAllEntries();

    // top n
    std::sort(entries.begin(), entries.end(), byCountDesc);

    printStep("Top 20 Words by Frequency");
    int limit = n;
    if ((int)entries.size() < limit)
    {
        limit = (int)entries.size();
    }
    for (int i = 0; i < limit; i++)
    {
        std::cout << std::left << std::setw(28) << entries[i].first
                  << entries[i].second << std::endl;
    }

    // bottom n
    std::sort(entries.begin(), entries.end(), byCountAsc);

    printStep("Bottom 20 Words by Frequency");
    limit = n;
    if ((int)entries.size() < limit)
    {
        limit = (int)entries.size();
    }
    for (int i = 0; i < limit; i++)
    {
        std::cout << std::left << std::setw(28) << entries[i].first
                  << entries[i].second << std::endl;
    }
}

int main()
{
    // ====================================================
    // Section 0: Hash Function Verification
    // ====================================================
    printSection("Section 0: Hash Function Verification");

    bool allPassed = true;

    // check modHash on all six words
    if (!checkModHash("hello",    532))  { allPassed = false; }
    if (!checkModHash("world",    552))  { allPassed = false; }
    if (!checkModHash("hash",     420))  { allPassed = false; }
    if (!checkModHash("computer", 879))  { allPassed = false; }
    if (!checkModHash("turing",   665))  { allPassed = false; }
    if (!checkModHash("lambda",   609))  { allPassed = false; }

    std::cout << std::endl;

    // check hornerHash on the same words
    if (!checkHornerHash("hello",    17196)) { allPassed = false; }
    if (!checkHornerHash("world",    15800)) { allPassed = false; }
    if (!checkHornerHash("hash",     15627)) { allPassed = false; }
    if (!checkHornerHash("computer", 4639))  { allPassed = false; }
    if (!checkHornerHash("turing",   9021))  { allPassed = false; }
    if (!checkHornerHash("lambda",   12240)) { allPassed = false; }

    std::cout << std::endl;

    if (!allPassed)
    {
        std::cout << "One or more hash function tests failed. "
                  << "Fix the hash functions before continuing."
                  << std::endl;
        return 1;
    }

    std::cout << "All hash function tests passed." << std::endl;

    // ====================================================
    // Section A: Mod-Based Hash Analysis
    // ====================================================
    printSection("Section A: Mod-Based Hash Analysis");

    HashTable<std::string, int> modTable(TABLE_SIZE, modHash<std::string>);
    int modTotalWords = loadText(TEXT_FILE, modTable);

    printStats(modTable, modTotalWords);
    printTopAndBottom(modTable, 20);

    // ====================================================
    // Section B: Horner Hash Analysis
    // ====================================================
    printSection("Section B: Horner Hash Analysis");

    HashTable<std::string, int> hornerTable(TABLE_SIZE, hornerHash<std::string>);
    int hornerTotalWords = loadText(TEXT_FILE, hornerTable);

    printStats(hornerTable, hornerTotalWords);
    printTopAndBottom(hornerTable, 20);


    std::cout << std::endl;
    std::cout << "============================================" << std::endl;
    std::cout << "  Analysis complete." << std::endl;
    std::cout << "============================================" << std::endl;

    return 0;
}
