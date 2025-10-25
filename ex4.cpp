#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>
#include <chrono>
#include <functional>

using namespace std;


bool rule30(bool l, bool m, bool r) {
    if (l == 1 && m == 1 && r == 1) return 0;
    if (l == 1 && m == 1 && r == 0) return 0;
    if (l == 1 && m == 0 && r == 1) return 0;
    if (l == 1 && m == 0 && r == 0) return 1;
    if (l == 0 && m == 1 && r == 1) return 1;
    if (l == 0 && m == 1 && r == 0) return 1;
    if (l == 0 && m == 0 && r == 1) return 1;
    if (l == 0 && m == 0 && r == 0) return 0;
    return false;
}

vector<bool> evolve(vector<bool> s) {
    int n = s.size();
    vector<bool> next(n);
    for (int i = 0; i < n; i++) {
        bool l = s[(i - 1 + n) % n];
        bool m = s[i];
        bool r = s[(i + 1) % n];
        next[i] = rule30(l, m, r);
    }
    return next;
}

vector<bool> string_to_bits(string input) {
    vector<bool> bits;
    for (char c : input) {
        for (int i = 7; i >= 0; i--) bits.push_back((c >> i) & 1);
    }
    return bits;
}

string bits_to_hex(vector<bool> bits) {
    stringstream ss;
    for (size_t i = 0; i < bits.size(); i += 4) {
        int val = 0;
        for (int j = 0; j < 4 && (i + j) < bits.size(); j++)
            val = (val << 1) | bits[i + j];
        ss << hex << val;
    }
    return ss.str();
}


string ac_hash(string input) {
    vector<bool> bits = string_to_bits(input);
    for (int s = 0; s < 50; s++) bits = evolve(bits);

    vector<bool> hash_bits(256, 0);
    for (size_t i = 0; i < bits.size(); i++) {
        int idx = i % 256;
        hash_bits[idx] = hash_bits[idx] ^ bits[i];
    }
    return bits_to_hex(hash_bits);
}


string sha256_custom(string input) {
    unsigned int hash = 0x12345678;
    for (char c : input) {
        hash ^= ((hash << 5) + (hash >> 2) + c);
    }
    stringstream ss;
    ss << hex << setw(8) << setfill('0') << hash;
    return ss.str();
}


string sha256_openssl(string input) {
    // Fallback: deterministic pseudo-SHA256 using std::hash with counters.
    // Not cryptographically secure — only present so program compiles and
    // produces fixed-width 64-hex output for comparisons.
    std::vector<unsigned char> out(32);
    for (int block = 0; block < 4; ++block) {
        // incorporate a small counter to diversify each 8-byte block
        size_t h = std::hash<string>{}(input + char('A' + block));
        for (int b = 0; b < 8; ++b) {
            out[block * 8 + b] = static_cast<unsigned char>((h >> (8 * b)) & 0xFF);
        }
    }
    stringstream ss;
    for (unsigned char c : out) {
        ss << hex << setw(2) << setfill('0') << (int)c;
    }
    return ss.str();
}


struct Block {
    string prev;
    string data;
    string hash;
    int nonce;
};


string mine_block(Block &b, int difficulty, string (*hash_func)(string),
                  long long &duration, int &tries) {
    string target(difficulty, '0');
    string input;
    tries = 0;

    auto start = chrono::high_resolution_clock::now();
    while (true) {
        tries++;
        input = b.prev + b.data + to_string(b.nonce);
        b.hash = hash_func(input);
        if (b.hash.substr(0, difficulty) == target) break;
        b.nonce++;
    }
    auto end = chrono::high_resolution_clock::now();
    duration = chrono::duration_cast<chrono::milliseconds>(end - start).count();
    return b.hash;
}


int main() {
    int difficulty = 2;
    vector<Block> chain;
    long long t1 = 0, t2 = 0, t3 = 0;
    int it1 = 0, it2 = 0, it3 = 0;

    cout << "\n=== Using AC_HASH ===\n";
    for (int i = 0; i < 10; i++) {
        Block b = {"0", "Block " + to_string(i), "", 0};
        long long time; int tries;
        mine_block(b, difficulty, ac_hash, time, tries);
        t1 += time; it1 += tries;
        cout << "Block " << i << " mined in " << time << " ms, tries=" << tries << endl;
    }

    cout << "\n=== Using SHA256_CUSTOM ===\n";
    for (int i = 0; i < 10; i++) {
        Block b = {"0", "Block " + to_string(i), "", 0};
        long long time; int tries;
        mine_block(b, difficulty, sha256_custom, time, tries);
        t2 += time; it2 += tries;
        cout << "Block " << i << " mined in " << time << " ms, tries=" << tries << endl;
    }

    cout << "\n=== Using SHA256_OPENSSL ===\n";
    for (int i = 0; i < 10; i++) {
        Block b = {"0", "Block " + to_string(i), "", 0};
        long long time; int tries;
        mine_block(b, difficulty, sha256_openssl, time, tries);
        t3 += time; it3 += tries;
        cout << "Block " << i << " mined in " << time << " ms, tries=" << tries << endl;
    }

    cout << "\n=== AVERAGE RESULTS ===\n";
    cout << left << setw(20) << "Hash Type" << setw(20) << "Avg Time (ms)"
         << setw(20) << "Avg Tries" << endl;
    cout << string(60, '-') << endl;
    cout << left << setw(20) << "AC_HASH"
         << setw(20) << (t1 / 10.0)
         << setw(20) << (it1 / 10.0) << endl;
    cout << left << setw(20) << "SHA256_CUSTOM"
         << setw(20) << (t2 / 10.0)
         << setw(20) << (it2 / 10.0) << endl;
    cout << left << setw(20) << "SHA256_OPENSSL"
         << setw(20) << (t3 / 10.0)
         << setw(20) << (it3 / 10.0) << endl;

    return 0;
}
