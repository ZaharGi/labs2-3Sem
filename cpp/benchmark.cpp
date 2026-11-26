#include <iostream>
#include <string>
#include <vector>
#include <chrono>
#include <random>
#include <iomanip>
#include "hashset.h"
#include "cuckoo.h"

using namespace std;
using Clock = chrono::high_resolution_clock;

static string randomString(mt19937& rng, int len = 10) {
    static const char alphabet[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    uniform_int_distribution<int> dist(0, sizeof(alphabet) - 2);
    string s; s.reserve(len);
    for (int i = 0; i < len; ++i) s += alphabet[dist(rng)];
    return s;
}

static double ms(Clock::time_point a, Clock::time_point b) {
    return chrono::duration<double, milli>(b - a).count();
}

//Тест для метода Цепочек
void benchmarkChains(int N) {
    mt19937 rng(42);
    vector<string> keys;
    for (int i = 0; i < N; ++i) keys.push_back(randomString(rng));

    HashSet set;
    auto t0 = Clock::now();
    for (auto& k : keys) set.add(k);
    auto t1 = Clock::now();
    double tAdd = ms(t0, t1);

    t0 = Clock::now();
    for (auto& k : keys) set.at(k);
    t1 = Clock::now();
    double tAt = ms(t0, t1);

    t0 = Clock::now();
    for (auto& k : keys) set.del(k);
    t1 = Clock::now();
    double tDel = ms(t0, t1);

    cout << left << setw(12) << "Цепочки" << setw(8) << N
         << setw(12) << fixed << setprecision(3) << tAdd
         << setw(12) << tAt
         << setw(12) << tDel << "\n";
}

//Тест для метода Кукушки
void benchmarkCuckoo(int N) {
    mt19937 rng(42);
    vector<string> keys;
    for (int i = 0; i < N; ++i) keys.push_back(randomString(rng));

    CuckooHashSet set;
    auto t0 = Clock::now();
    for (auto& k : keys) set.add(k);
    auto t1 = Clock::now();
    double tAdd = ms(t0, t1);

    t0 = Clock::now();
    for (auto& k : keys) set.at(k);
    t1 = Clock::now();
    double tAt = ms(t0, t1);

    t0 = Clock::now();
    for (auto& k : keys) set.del(k);
    t1 = Clock::now();
    double tDel = ms(t0, t1);

    cout << left << setw(12) << "Кукушка" << setw(8) << N
         << setw(12) << fixed << setprecision(3) << tAdd
         << setw(12) << tAt
         << setw(12) << tDel << "\n";
}

void benchmarkCollisionsChains(int cap, int perBucket) {
    HashSet set(cap);
    mt19937 rng(123);
    vector<vector<string>> buckets(cap);

    while (true) {
        string s = randomString(rng, 6);
        uint64_t h = 14695981039346656037ULL;
        for (char c : s) { h ^= (uint64_t)c; h *= 1099511628211ULL; }
        int idx = (int)(h & (cap - 1));
        
        bool dup = false;
        for (auto& x : buckets[idx]) if (x == s) { dup = true; break; }
        if (dup) continue;
        buckets[idx].push_back(s);

        bool done = true;
        for (int i = 0; i < cap; ++i)
            if ((int)buckets[i].size() < perBucket) { done = false; break; }
        if (done) break;
    }

    auto t0 = Clock::now();
    for (int i = 0; i < cap; ++i)
        for (auto& s : buckets[i]) set.add(s);
    auto t1 = Clock::now();
    double tAdd = ms(t0, t1);

    t0 = Clock::now();
    for (int i = 0; i < cap; ++i)
        for (auto& s : buckets[i]) set.at(s);
    t1 = Clock::now();
    double tAt = ms(t0, t1);

    t0 = Clock::now();
    for (int i = 0; i < cap; ++i)
        for (auto& s : buckets[i]) set.del(s);
    t1 = Clock::now();
    double tDel = ms(t0, t1);

    cout << "Цепочки (Коллизии): cap=" << cap 
         << ", эл/корзина=" << perBucket
         << " | add=" << tAdd << " ms, at=" << tAt 
         << " ms, del=" << tDel << " ms\n";
}

void runBenchmark() {
    cout << "Сравнение методов разрешения коллизий\n";
    cout << left << setw(12) << "Метод" << setw(8) << "N"
         << setw(12) << "add(ms)"
         << setw(12) << "at(ms)"
         << setw(12) << "del(ms)" << "\n";
    cout << string(56, '-') << "\n";

    for (int N : {1000, 5000, 10000, 50000}) {
        benchmarkChains(N);
        benchmarkCuckoo(N);
        cout << "\n";
    }
    cout << "\nКоллизии\n";
    benchmarkCollisionsChains(64, 16);
    benchmarkCollisionsChains(64, 64);
}
