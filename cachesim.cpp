// cachesim.cpp
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <numeric>

using namespace std;

// Models one cache line with valid bit and tag
struct Line {
    bool valid = false;
    unsigned int tag = 0;
};

// A set with multiple ways and LRU tracking 
// lru[0] is least recently used / oldest entry, and lru.back() is most recently used / newest entry
struct Set {
    vector<Line> ways;
    vector<int> lru;

    explicit Set(unsigned int associativity)
        : ways(associativity), lru(associativity) {
        iota(lru.begin(), lru.end(), 0); 
    }

    // Return index of way containing tag, or -1 if miss
    // Scans ways in this set and returns the way index if it it finds a valid line whose tag matches
    int find_hit(unsigned int tag) const {
        for (int i = 0; i < static_cast<int>(ways.size()); ++i) {
            if (ways[i].valid && ways[i].tag == tag) return i;
        }
        return -1;
    }

    // Moves way_idx to MRU position
    void touch(int way_idx) {
        auto it = find(lru.begin(), lru.end(), way_idx);
        if (it != lru.end()) {
            int v = *it;
            lru.erase(it);
            lru.push_back(v);
        }
    }

    // Place tag into an invalid way if available, otherwise evict LRU
    // If the set is full, it evicts the LRU way
    int fill(unsigned int tag) {
        for (int i = 0; i < static_cast<int>(ways.size()); ++i) {
            if (!ways[i].valid) {
                ways[i].valid = true;
                ways[i].tag = tag;
                touch(i);
                return i;
            }
        }
        // Evict LRU
        int victim = lru.front();
        lru.erase(lru.begin());
        ways[victim].valid = true;
        ways[victim].tag = tag;
        lru.push_back(victim);
        return victim;
    }
};

// Validates that x is a power of two
static bool is_power_of_two(unsigned int x) {
    return x && ((x & (x - 1)) == 0);
}

int main(int argc, char* argv[]) {
    if (argc != 4) {
        cerr << "Usage: " << argv[0]
             << " num_entries associativity memory_reference_file" << endl;
        return 1;
    }

    unsigned int num_entries = 0;
    unsigned int associativity = 0;
    try {
        num_entries = static_cast<unsigned int>(stoul(argv[1]));
        associativity = static_cast<unsigned int>(stoul(argv[2]));
    } 
    catch (...) {
        cerr << "Error: num_entries and associativity must be positive integers." << endl;
        return 1;
    }

    string mem_file = argv[3];

    if (!is_power_of_two(num_entries)) {
        cerr << "Error: num_entries must be a power of two." << endl;
        return 1;
    }
    
    if (associativity == 0 || (num_entries % associativity) != 0) {
        cerr << "Error: associativity must be > 0 and evenly divide num_entries." << endl;
        return 1;
    }


    // Builds the cache as a vector of sets, each having associativity number of ways
    const unsigned int num_sets = num_entries / associativity;
    vector<Set> sets;
    sets.reserve(max(1u, num_sets));
    for (unsigned int s = 0; s < max(1u, num_sets); ++s) {
        sets.emplace_back(associativity);
    }

    // Open memory reference file
    ifstream in(mem_file);
    if (!in) {
        cerr << "Error opening file: " << mem_file << "" << endl;
        return 1;
    }

    // Writes results to the file 
    ofstream out("cache sim output");
    if (!out) {
        cerr << "Error: could not open output file \"cache sim output\"." << endl;
        return 1;
    }

    unsigned long long addr_ull;
    while (in >> addr_ull) {
        unsigned int addr = static_cast<unsigned int>(addr_ull);

        unsigned int index = (num_sets == 0) ? 0u : (addr % num_sets);
        unsigned int tag   = (num_sets == 0) ? addr : (addr / num_sets);

        Set& set = sets[index];
        int way = set.find_hit(tag);
        if (way >= 0) {
            set.touch(way);
            out << addr << " : HIT" << endl;
        } else {
            set.fill(tag);
            out << addr << " : MISS" << endl;
        }
    }

    return 0;
}
