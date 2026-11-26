#include "cuckoo.h"
#include <iostream>
#include <algorithm>

uint64_t CuckooHashSet::hash1(const std::string& s) const {
    uint64_t h = 14695981039346656037ULL;
    for (char c : s) { 
        h ^= (uint64_t)c; 
        h *= 1099511628211ULL; 
    }
    return h & (capacity - 1);
}

uint64_t CuckooHashSet::hash2(const std::string& s) const {
    uint64_t h = 14695981039346656037ULL ^ 0x9e3779b97f4a7c15ULL; 
    for (char c : s) { 
        h ^= (uint64_t)c; 
        h *= 1099511628211ULL; 
    }
    return h & (capacity - 1);
}

CuckooHashSet::CuckooHashSet(int initialCap) : capacity(initialCap), count(0) {
    if (capacity < 2) capacity = 2;
    
    int p = 1; 
    while (p < capacity) p <<= 1;
    capacity = p;
    
    table1.assign(capacity, Entry());
    table2.assign(capacity, Entry());
}

void CuckooHashSet::rehash() {
    std::vector<Entry> old1 = table1;
    std::vector<Entry> old2 = table2;
    
    capacity *= 2;
    table1.assign(capacity, Entry());
    table2.assign(capacity, Entry());
    count = 0;
    
    for (const auto& e : old1) if (e.occupied) add(e.key);
    for (const auto& e : old2) if (e.occupied) add(e.key);
}

void CuckooHashSet::place(std::string key, int max_loops) {
    std::string current = key;
    
    for (int i = 0; i < max_loops; ++i) {
        int pos1 = hash1(current);
        if (!table1[pos1].occupied) {
            table1[pos1].key = current;
            table1[pos1].occupied = true;
            return;
        }
        std::swap(current, table1[pos1].key);

        int pos2 = hash2(current);
        if (!table2[pos2].occupied) {
            table2[pos2].key = current;
            table2[pos2].occupied = true;
            return;
        }

        std::swap(current, table2[pos2].key);
    }
    
    rehash();
    add(current); 
}

void CuckooHashSet::add(const std::string& k) {
    if (at(k)) return;
    place(k);
    count++;
    
    if (count * 2 > capacity) {
        rehash();
    }
}

bool CuckooHashSet::at(const std::string& k) const {

    int p1 = hash1(k);
    if (table1[p1].occupied && table1[p1].key == k) return true;
    
    int p2 = hash2(k);
    if (table2[p2].occupied && table2[p2].key == k) return true;
    
    return false;
}

bool CuckooHashSet::del(const std::string& k) {
    int p1 = hash1(k);
    if (table1[p1].occupied && table1[p1].key == k) {
        table1[p1].occupied = false;
        count--;
        return true;
    }
    
    int p2 = hash2(k);
    if (table2[p2].occupied && table2[p2].key == k) {
        table2[p2].occupied = false;
        count--;
        return true;
    }
    
    return false;
}
