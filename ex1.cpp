#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <sstream>

std::vector<bool> init_state(std::vector<bool> initial_bits) {
    std::vector<bool> state = initial_bits;
    return state;
}

std::vector<bool> create_center_state(int n) {
    std::vector<bool> s(n, false);
    if (n > 0) s[n/2] = true;
    return s;
}

bool rule30(bool gauche, bool milieu, bool droite) {
    if (gauche == 1 && milieu == 1 && droite == 1) return 0;
    if (gauche == 1 && milieu == 1 && droite == 0) return 0;
    if (gauche == 1 && milieu == 0 && droite == 1) return 0;
    if (gauche == 1 && milieu == 0 && droite == 0) return 1;
    if (gauche == 0 && milieu == 1 && droite == 1) return 1;
    if (gauche == 0 && milieu == 1 && droite == 0) return 1;
    if (gauche == 0 && milieu == 0 && droite == 1) return 1;
    if (gauche == 0 && milieu == 0 && droite == 0) return 0;
    return (gauche && !milieu && !droite) || (!gauche && (milieu || droite));
}

std::vector<bool> evolve(const std::vector<bool>& state, bool wrap) {
    int n = state.size();
    std::vector<bool> next_state(n);

    for (int i = 0; i < n; i++) {
        bool gauche, milieu, droite;
        milieu = state[i];

        if (wrap) {
            gauche = state[(i - 1 + n) % n];  
            droite = state[(i + 1) % n];      
        } else {
            gauche = (i - 1 >= 0) ? state[i - 1] : false;
            droite = (i + 1 < n) ? state[i + 1] : false;
        }

        next_state[i] = rule30(gauche, milieu, droite);
    }

    return next_state;
}

void print_state(const std::vector<bool>& state) {
    for (bool cell : state) {
        // 0 : . and 1 : #
        std::cout << (cell ? '#' : '.');
    }
    std::cout << std::endl;
}

int main(int argc, char** argv) {
    // Defaults
    int size = 101;          
    int steps = 200;         
    bool wrap = true;        

    if (argc > 1) size = std::max(1, std::atoi(argv[1]));
    if (argc > 2) steps = std::max(1, std::atoi(argv[2]));
    if (argc > 3) wrap = (std::atoi(argv[3]) != 0);

    std::vector<bool> state = create_center_state(size);

    std::unordered_map<std::string,int> seen;
    auto state_to_string = [](const std::vector<bool>& s)->std::string {
        std::string out;
        out.reserve(s.size());
        for (bool b : s) out.push_back(b ? '1' : '0');
        return out;
    };

    for (int gen = 0; gen < steps; gen++) {
        print_state(state);

        std::string key = state_to_string(state);
        auto it = seen.find(key);
        if (it != seen.end()) {
            int first_seen = it->second;
            int period = gen - first_seen;
            std::cout << "Cycle detected: generation " << first_seen
                      << " -> " << gen-1 << "  (period = " << period << ")\n";
            break;
        }
        seen.emplace(std::move(key), gen);

        state = evolve(state, wrap);
    }

    return 0;
}
