#include <iostream>
#include <string>
#include <bitset>
#include <cmath>
using namespace std;

string ac_hash(string msg) {
    unsigned int hash = 0;
    for (size_t i = 0; i < msg.size(); i++) {
        hash = hash * 31 + msg[i];
    }
    // convert to hex
    string hex = "";
    const char *hexChars = "0123456789abcdef";
    for (int i = 0; i < 8; i++) {
        hex = hexChars[hash % 16] + hex;
        hash = hash / 16;
    }
    return hex;
}

string hexToBinary(string hex) {
    string bin = "";
    for (size_t i = 0; i < hex.size(); i++) {
        char c = hex[i];
        int val;
        if (c >= '0' && c <= '9') val = c - '0';
        else val = 10 + (c - 'a');
        string bits = bitset<4>(val).to_string();
        bin += bits;
    }
    return bin;
}

int countBitDiff(string b1, string b2) {
    if (b1.size() != b2.size()) return -1;
    int diff = 0;
    for (size_t i = 0; i < b1.size(); i++) {
        if (b1[i] != b2[i]) diff++;
    }
    return diff;
}

int main() {
    string msg = "hello";
    string msg2 = msg;
    msg2[0] = msg2[0] ^ 1; 

    string h1 = ac_hash(msg);
    string h2 = ac_hash(msg2);

    string b1 = hexToBinary(h1);
    string b2 = hexToBinary(h2);

    int diff = countBitDiff(b1, b2);
    double percent = (diff * 100.0) / b1.size();

    cout << "Message 1: " << msg << endl;
    cout << "Message 2: " << msg2 << endl;
    cout << "Hash 1: " << h1 << endl;
    cout << "Hash 2: " << h2 << endl;
    cout << "Bits different: " << diff << "/" << b1.size() << endl;
    cout << "Avalanche effect: " << percent << " %" << endl;

    return 0;
}

