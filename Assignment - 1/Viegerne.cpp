#include <bits/stdc++.h>
using namespace std;

char encChar(char p, char k) {
    int base = isupper(p) ? 'A' : 'a';
    int P = toupper(p) - 'A';
    int K = toupper(k) - 'A';
    int C = (P + K) % 26;
    return char(base + C);
}

char decChar(char c, char k) {
    int base = isupper(c) ? 'A' : 'a';
    int C = toupper(c) - 'A';
    int K = toupper(k) - 'A';
    int P = (C - K) % 26;
    if (P < 0) P += 26;
    return char(base + P);
}

string vigenereEncrypt(const string& text, const string& key) {
    string out; out.reserve(text.size());
    int ki = 0, n = key.size();
    for (char ch : text) {
        if (isalpha(ch)) {
            out.push_back(encChar(ch, key[ki % n]));
            ki++;
        } else {
            out.push_back(ch); 
        }
    }
    return out;
}

string vigenereDecrypt(const string& text, const string& key) {
    string out; out.reserve(text.size());
    int ki = 0, n = key.size();
    for (char ch : text) {
        if (isalpha(ch)) {
            out.push_back(decChar(ch, key[ki % n]));
            ki++;
        } else {
            out.push_back(ch);
        }
    }
    return out;
}

int main() {
    string pt = "HELLO WORLD";
    string key = "KEY";
    string ct = vigenereEncrypt(pt, key);
    string rec = vigenereDecrypt(ct, key);

    cout << "Plain : " << pt  << "\n";
    cout << "Key   : " << key << "\n";
    cout << "Cipher: " << ct  << "\n";
    cout << "Dec   : " << rec << "\n";
}
