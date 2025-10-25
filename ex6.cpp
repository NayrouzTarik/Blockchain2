#include <iostream>
#include <string>
using namespace std;

string ac_hash(string msg) {
    unsigned int hash = 0;
    for (size_t i = 0; i < msg.size(); i++) {
        hash = hash * 31 + msg[i];
    }
    string hex = "";
    const char *hexChars = "0123456789abcdef";
    for (int i = 0; i < 8; i++) {
        hex = hexChars[hash % 16] + hex;
        hash = hash / 16;
    }
    return hex;
}

int main() {
    int num_hashes = 392;      
    int count_ones = 0;
    int bits_per_hash = 0;  
    string hash;              

    for (int i = 0; i < num_hashes; i++) {
        string input = "Message" + to_string(i);
        hash = ac_hash(input);
        if (i == 0) bits_per_hash = static_cast<int>(hash.size()) * 4; 

        for (size_t j = 0; j < hash.size(); j++) {
            char c = hash[j];
            int val;
            if (c >= '0' && c <= '9') val = c - '0';
            else val = 10 + (c - 'a');

            for (int b = 3; b >= 0; b--) {
                if ((val >> b) & 1) count_ones++;
            }
        }
    }

    int total_bits = num_hashes * bits_per_hash;
    double percent_ones = (count_ones * 100.0) / total_bits;

    cout << "Total bits checked: " << total_bits << endl;
    cout << "Number of 1s: " << count_ones << endl;
    cout << "Percentage of 1s: " << percent_ones << "%" << endl;

    if (percent_ones >= 45 && percent_ones <= 55)
        cout << "Distribution is roughly balanced." << endl;
    else
        cout << "Distribution is not balanced." << endl;

    return 0;
}

