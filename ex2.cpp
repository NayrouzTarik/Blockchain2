// #etape1 : je prend mon car je le rend en ascii puis binaire 
// #etape2 : mekle
// #etape 3 : XOR
// #etape 4 : a real hashing comparaison function


#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>

bool rule30(bool gauche, bool milieu, bool droite) {
    if (gauche == 1 && milieu == 1 && droite == 1) return 0;
    if (gauche == 1 && milieu == 1 && droite == 0) return 0;
    if (gauche == 1 && milieu == 0 && droite == 1) return 0;
    if (gauche == 1 && milieu == 0 && droite == 0) return 1;
    if (gauche == 0 && milieu == 1 && droite == 1) return 1;
    if (gauche == 0 && milieu == 1 && droite == 0) return 1;
    if (gauche == 0 && milieu == 0 && droite == 1) return 1;
    if (gauche == 0 && milieu == 0 && droite == 0) return 0;
    return false; 
}

std::vector<bool> evolve(const std::vector<bool>& state, uint32_t rule) {
    int n = state.size();
    std::vector<bool> next_state(n);

    for (int i = 0; i < n; i++) {
        bool gauche = state[(i - 1 + n) % n];
        bool milieu = state[i];
        bool droite = state[(i + 1) % n];

        next_state[i] = rule30(gauche, milieu, droite);
    }
    return next_state;
}

std::vector<bool> string_to_bits(const std::string& input) {
    std::vector<bool> bits;
    for (char c : input) {
        for (int i = 7; i >= 0; i--) {
            bits.push_back((c >> i) & 1);
        }
    }
    return bits;
}

std::string bits_to_hex(const std::vector<bool>& bits) {
    std::stringstream ss;
    for (size_t i = 0; i < bits.size(); i += 4) {
        int value = 0;
        for (size_t j = 0; j < 4 && (i + j) < bits.size(); j++) {
            value = (value << 1) | bits[i + j];
        }
        ss << std::hex << value;
    }
    return ss.str();
}

std::string ac_hash(const std::string& input, uint32_t rule, size_t steps) {
    std::vector<bool> bits = string_to_bits(input);

    for (size_t s = 0; s < steps; s++) {
        bits = evolve(bits, rule);
    }

    std::vector<bool> hash_bits(256, 0);
    for (size_t i = 0; i < bits.size(); i++) {
        size_t idx = i % 256;
        hash_bits[idx] = (hash_bits[idx] ^ bits[i]);
    }

    return bits_to_hex(hash_bits);
}

int main() {
    std::string input1 = "Hello";
    std::string input2 = "Hella";

    std::string hash1 = ac_hash(input1, 30, 100);
    std::string hash2 = ac_hash(input2, 30, 100);

    std::cout << "Input1: " << input1 << " -> hash: " << hash1 << std::endl;
    std::cout << "Input2: " << input2 << " -> hash: " << hash2 << std::endl;

    if (hash1 != hash2) {
        std::cout << "hashes are different." << std::endl;
    } else {
        std::cout << "hashes are identical!" << std::endl;
    }

    return 0;
}
