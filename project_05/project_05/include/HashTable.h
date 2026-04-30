// HashTable.h
// CS 302 - Project 5: Word Frequency Analyzer

// Hash table implementation using chaining for collision resolution.
// Inherits from HashTableInterface<K, V>.

// See project_05.md for full requirements.

#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include "HashTableInterface.h"
#include "HashTableEntry.h"
#include <vector>
#include <list>
#include <utility>
#include <functional>
using namespace std;

template<class K, class V>
class HashTable : public HashTableInterface<K, V>
{
private:

    // the table is a vector of buckets, each bucket is a list
    // of entries that hashed to the same index. vector gives
    // us O(1) index access for the bucket lookup, and list is
    // fine for the chain since we only ever scan it.
    std::vector<std::list<HashTableEntry<K, V>>> buckets_;
    int tableSize_;
    int totalEntries_;
    std::function<int(const K&, int)> hashFn_;

public:

    // ---------------------------------------------------------
    // Constructor
    //   Initializes the hash table with the given number of
    //   buckets and a hash function to use for all insert and
    //   find operations. Use a prime number for tableSize
    //   (recommended: 19997).
    //
    //   Example usage:
    //     HashTable<std::string, int> table(19997, modHash);
    //     HashTable<std::string, int> table(19997, hornerHash);
    //
    //   std::function lets you pass a function as a parameter.
    //   Store it and call it like any other function:
    //     hashFn_(key, tableSize_)
    // ---------------------------------------------------------
    HashTable(int tableSize,
              std::function<int(const K&, int)> hashFn)
    {
        tableSize_ = tableSize;
        totalEntries_ = 0;
        hashFn_ = hashFn;
        // give the vector tableSize empty buckets up front
        buckets_.resize(tableSize_);
    }

    // ------------------------------------------
    // Destructor
    // ------------------------------------------
    ~HashTable()
    {
        // nothing to clean up by hand. vector and list manage
        // their own memory and HashTableEntry has no pointers,
        // so the default cleanup handles everything.
    }

    // ---------------------------------------------------------
    // insert
    //   Hash the key to find its bucket.
    //   Search the bucket's chain for an existing entry.
    //   If found, increment its value by 1.
    //   If not found, add a new HashTableEntry with value 1.
    // ---------------------------------------------------------
    void insert(const K& key) override
    {
        int index = hashFn_(key, tableSize_);

        // walk the chain to see if the key is already there
        typename std::list<HashTableEntry<K, V>>::iterator it;
        for (it = buckets_[index].begin(); it != buckets_[index].end(); ++it)
        {
            if (it->key == key)
            {
                it->value = it->value + 1;
                return;
            }
        }

        // not in the chain, add it with value 1
        buckets_[index].push_back(HashTableEntry<K, V>(key, 1));
        totalEntries_++;
    }

    // ---------------------------------------------------------
    // find
    //   Hash the key to find its bucket.
    //   Search the bucket's chain for a matching entry.
    //   Return its value if found, or 0 if not found.
    // ---------------------------------------------------------
    V find(const K& key) const override
    {
        int index = hashFn_(key, tableSize_);

        typename std::list<HashTableEntry<K, V>>::const_iterator it;
        for (it = buckets_[index].begin(); it != buckets_[index].end(); ++it)
        {
            if (it->key == key)
            {
                return it->value;
            }
        }
        return 0;
    }

    // ---------------------------------------------------------
    // getLoadFactor
    //   Total number of entries divided by table size.
    //   A load factor near 1.0 means the table is well utilized.
    // ---------------------------------------------------------
    double getLoadFactor() const override
    {
        return (double)totalEntries_ / (double)tableSize_;
    }

    // ---------------------------------------------------------
    // getLongestChain
    //   Iterate all buckets. Return the maximum chain length.
    // ---------------------------------------------------------
    int getLongestChain() const override
    {
        int longest = 0;
        for (int i = 0; i < tableSize_; i++)
        {
            int len = (int)buckets_[i].size();
            if (len > longest)
            {
                longest = len;
            }
        }
        return longest;
    }

    // ---------------------------------------------------------
    // getShortestChain
    //   Iterate all buckets. Return the minimum non-empty chain length.
    //   Only consider buckets that have at least one entry.
    // ---------------------------------------------------------
    int getShortestChain() const override
    {
        int shortest = -1;
        for (int i = 0; i < tableSize_; i++)
        {
            int len = (int)buckets_[i].size();
            if (len > 0)
            {
                if (shortest == -1 || len < shortest)
                {
                    shortest = len;
                }
            }
        }
        // if every bucket was empty just give back 0
        if (shortest == -1)
        {
            return 0;
        }
        return shortest;
    }

    // ---------------------------------------------------------
    // getAverageChainLength
    //   Sum the lengths of all non-empty chains.
    //   Divide by the number of non-empty buckets.
    // ---------------------------------------------------------
    double getAverageChainLength() const override
    {
        int sum = 0;
        int nonEmpty = 0;
        for (int i = 0; i < tableSize_; i++)
        {
            int len = (int)buckets_[i].size();
            if (len > 0)
            {
                sum += len;
                nonEmpty++;
            }
        }
        if (nonEmpty == 0)
        {
            return 0.0;
        }
        return (double)sum / (double)nonEmpty;
    }

    // ---------------------------------------------------------
    // getAllEntries
    //   Collect all key-value pairs from every bucket into a
    //   single vector of pairs. The driver will sort this vector
    //   to produce the top 20 and bottom 20 frequency lists.
    // ---------------------------------------------------------
    std::vector<std::pair<K, V>> getAllEntries() const override
    {
        std::vector<std::pair<K, V>> result;
        for (int i = 0; i < tableSize_; i++)
        {
            typename std::list<HashTableEntry<K, V>>::const_iterator it;
            for (it = buckets_[i].begin(); it != buckets_[i].end(); ++it)
            {
                result.push_back(std::make_pair(it->key, it->value));
            }
        }
        return result;
    }

}; // end HashTable

#endif
