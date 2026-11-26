#ifndef CUCKOO_H
#define CUCKOO_H
#include <string>
#include <vector>
#include <cstdint>

class CuckooHashSet {
private:
    struct Entry {
        std::string key;
        bool occupied;
        Entry() : occupied(false) {}
    };
    
    std::vector<Entry> table1;
    std::vector<Entry> table2;
    int capacity;
    int count;

    uint64_t hash1(const std::string& s) const;
    uint64_t hash2(const std::string& s) const;
    void rehash();
    void place(std::string key, int max_loops = 100);

public:
    explicit CuckooHashSet(int initialCap = 16);
    
    void add(const std::string& k);
    bool at(const std::string& k) const;
    bool del(const std::string& k);
    
    int size() const { return count; }
    int capacitySize() const { return capacity; }
};
#endif
