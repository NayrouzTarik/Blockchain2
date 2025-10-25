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

struct Block {
    std::string previous_hash;
    std::string data;
    std::string hash;
    int nonce;

    Block(std::string prev, std::string d) : previous_hash(prev), data(d), nonce(0) {}
};

std::string HASH_MODE = "AC_HASH";

std::string calculate_block_hash(const Block& block) {
    std::string block_data = block.previous_hash + block.data + std::to_string(block.nonce);

    if (HASH_MODE == "AC_HASH") {
        return ac_hash(block_data, 30, 100); 
    } else {
        return "sha256_hash_placeholder";
    }
}

void mine_block(Block& block, int difficulty) {
    std::string target(difficulty, '0');

    do {
        block.nonce++;
        block.hash = calculate_block_hash(block);
    } while (block.hash.substr(0, difficulty) != target);

    std::cout << "Bloc miné: " << block.hash << std::endl;
}

bool is_block_valid(const Block& block) {
    std::string expected_hash = calculate_block_hash(block);
    return block.hash == expected_hash;
}

int main() {
    std::vector<Block> blockchain;

    Block genesis("0", "Genesis Block");
    mine_block(genesis, 2);
    blockchain.push_back(genesis);

    Block block1(blockchain.back().hash, "Transaction 1");
    mine_block(block1, 2);
    blockchain.push_back(block1);
    
    Block block2(blockchain.back().hash, "Transaction 2");
    mine_block(block2, 2);
    blockchain.push_back(block2);

    for (size_t i = 0; i < blockchain.size(); i++) {
        if (is_block_valid(blockchain[i])) {
            std::cout << "Bloc " << i << " valide." << std::endl;
        } else {
            std::cout << "Bloc " << i << " invalide !" << std::endl;
        }
    }
    return 0;
}
