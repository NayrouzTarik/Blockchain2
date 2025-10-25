#include <iostream>
#include <vector>
#include <string>
#include <chrono>
#include <iomanip>

using namespace std;

inline bool apply_rule(unsigned rule, bool l, bool m, bool r) {
    unsigned idx = (l << 2) | (m << 1) | r; // 111->7 ... 000->0
    return (rule >> idx) & 1u;
}

vector<bool> evolve(const vector<bool>& s, unsigned rule, bool wrap) {
    int n = (int)s.size();
    vector<bool> next(n);
    for (int i = 0; i < n; ++i) {
        bool l = wrap ? s[(i - 1 + n) % n] : (i - 1 >= 0 ? s[i - 1] : false);
        bool m = s[i];
        bool r = wrap ? s[(i + 1) % n] : (i + 1 < n ? s[i + 1] : false);
        next[i] = apply_rule(rule, l, m, r);
    }
    return next;
}

vector<bool> string_to_bits(const string& input) {
    vector<bool> bits;
    bits.reserve(input.size() * 8);
    for (unsigned char c : input) {
        for (int i = 7; i >= 0; --i) bits.push_back(((c >> i) & 1) != 0);
    }
    return bits;
}

string bits_to_hex(const vector<bool>& bits) {
    static const char* hexchars = "0123456789abcdef";
    string out;
    int n = (int)bits.size();
    int nibbles = (n + 3) / 4;
    out.reserve(nibbles);
    for (int ni = 0; ni < nibbles; ++ni) {
        int base = ni * 4;
        int val = 0;
        for (int b = 0; b < 4; ++b) {
            int idx = base + b;
            val = (val << 1) | (idx < n ? bits[idx] : 0);
        }
        out.push_back(hexchars[val & 0xF]);
    }
    return out;
}

vector<bool> ac_hash_bits(const string& input, unsigned rule, size_t steps, bool wrap=true) {
    vector<bool> bits = string_to_bits(input);
    for (size_t s = 0; s < steps; ++s) bits = evolve(bits, rule, wrap);

    vector<bool> hash_bits(256, false);
    for (size_t i = 0; i < bits.size(); ++i) {
        size_t idx = i % 256;
        hash_bits[idx] = hash_bits[idx] ^ bits[i];
    }
    return hash_bits;
}

string ac_hash_hex(const string& input, unsigned rule, size_t steps, bool wrap=true) {
    return bits_to_hex(ac_hash_bits(input, rule, steps, wrap));
}

int bitcount(const vector<bool>& v) {
    int c = 0;
    for (bool b : v) c += b ? 1 : 0;
    return c;
}

int bitdiff(const vector<bool>& a, const vector<bool>& b) {
    int n = (int)min(a.size(), b.size());
    int d = 0;
    for (int i = 0; i < n; ++i) if (a[i] != b[i]) ++d;
    return d;
}

int main() {
    const unsigned rules[3] = {30u, 90u, 110u};
    const string rule_names[3] = {"Rule30", "Rule90", "Rule110"};
    const int num_messages = 500;    
    const size_t steps = 100;        
    const bool wrap = true;        
    const bool flip_first_bit = true; 
    cout << "Running AC_HASH rule comparison (messages=" << num_messages << ", steps=" << steps << ")\n\n";

    struct Result { double avg_ms; double avg_avalanche_pct; double ones_pct; bool stable; };
    Result results[3];

    for (int ri = 0; ri < 3; ++ri) {
        unsigned rule = rules[ri];
        vector<vector<bool>> hashes_bits;
        hashes_bits.reserve(num_messages);
        // Warm runs + measure
        auto t0 = chrono::high_resolution_clock::now();
        for (int i = 0; i < num_messages; ++i) {
            string msg = "Message" + to_string(i);
            hashes_bits.push_back(ac_hash_bits(msg, rule, steps, wrap));
        }
        auto t1 = chrono::high_resolution_clock::now();
        double total_ms = chrono::duration<double, milli>(t1 - t0).count();

        bool stable = true;
        for (int i = 0; i < num_messages && stable; ++i) {
            string msg = "Message" + to_string(i);
            vector<bool> h2 = ac_hash_bits(msg, rule, steps, wrap);
            if (h2 != hashes_bits[i]) stable = false;
        }

        long long total_ones = 0;
        for (int i = 0; i < num_messages; ++i) total_ones += bitcount(hashes_bits[i]);
        double ones_pct = (total_ones * 100.0) / (num_messages * 256.0);

        long long total_diff_bits = 0;
        for (int i = 0; i < num_messages; ++i) {
            string msg = "Message" + to_string(i);
            string msg2 = msg;
            if (!msg2.empty()) {
                msg2[0] = msg2[0] ^ 1;
            }
            vector<bool> h2 = ac_hash_bits(msg2, rule, steps, wrap);
            total_diff_bits += bitdiff(hashes_bits[i], h2);
        }
        double avg_avalanche_pct = (total_diff_bits * 100.0) / (num_messages * 256.0);

        results[ri] = { total_ms / num_messages, avg_avalanche_pct, ones_pct, stable };

        cout << "=== " << rule_names[ri] << " (rule=" << rule << ") ===\n";
        cout << "Avg time per hash: " << fixed << setprecision(3) << results[ri].avg_ms << " ms\n";
        cout << "Stability (deterministic): " << (stable ? "YES" : "NO") << "\n";
        cout << "Average avalanche: " << fixed << setprecision(3) << results[ri].avg_avalanche_pct << " %\n";
        cout << "Fraction of 1 bits (uniformity): " << fixed << setprecision(3) << results[ri].ones_pct << " %\n\n";
    }

    cout << left << setw(12) << "Rule" << setw(20) << "Avg ms/hash" << setw(20) << "Avg Avalanche %" << setw(20) << "Ones %" << "Stable\n";
    cout << string(80, '-') << "\n";
    for (int ri = 0; ri < 3; ++ri) {
        cout << left << setw(12) << rule_names[ri]
             << setw(20) << fixed << setprecision(3) << results[ri].avg_ms
             << setw(20) << results[ri].avg_avalanche_pct
             << setw(20) << results[ri].ones_pct
             << (results[ri].stable ? "YES" : "NO") << "\n";
    }

    cout << "\nNotes:\n";
    cout << "- AC_HASH used: evolve " << steps << " steps, XOR-folding to 256 bits.\n";
    cout << "- Avalanche measured by flipping LSB of first char of each message.\n";
    cout << "- Uniformity is fraction of 1 bits across all produced 256-bit hashes.\n";

    return 0;
}
