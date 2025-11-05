#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> key = {
    {3, 3},
    {2, 5}
};

int modInverse(int a, int m = 26) {
    a = (a % m + m) % m;
    for (int x = 1; x < m; x++) {
        if ((a * x) % m == 1) return x;
    }
    return -1;
}

vector<vector<int>> inverseKey() {
    int det = key[0][0] * key[1][1] - key[0][1] * key[1][0]; 
    det = (det % 26 + 26) % 26;

    int detInv = modInverse(det, 26);
    if (detInv == -1) {
        throw runtime_error("Key matrix not invertible modulo 26");
    }

    vector<vector<int>> adj = {
        {key[1][1], -key[0][1]},
        {-key[1][0], key[0][0]}
    };

    vector<vector<int>> inv(2, vector<int>(2));
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            inv[i][j] = (detInv * adj[i][j]) % 26;
            if (inv[i][j] < 0) inv[i][j] += 26;
        }
    }
    return inv;
}

vector<int> multiply(const vector<vector<int>>& mat, const vector<int>& vec) {
    vector<int> result(2, 0);
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            result[i] += mat[i][j] * vec[j];
        }
        result[i] = (result[i] % 26 + 26) % 26;
    }
    return result;
}

string hillEncrypt(string plaintext) {
    string text = "";
    for (char c : plaintext) {
        if (isalpha(c)) text += toupper(c);
    }
    if (text.size() % 2 != 0) text += 'X';

    string ciphertext = "";
    for (size_t i = 0; i < text.size(); i += 2) {
        vector<int> block = {text[i] - 'A', text[i+1] - 'A'};
        vector<int> enc = multiply(key, block);
        ciphertext += char(enc[0] + 'A');
        ciphertext += char(enc[1] + 'A');
    }
    return ciphertext;
}


string hillDecrypt(string ciphertext) {
    vector<vector<int>> invKey = inverseKey();

    string plaintext = "";
    for (size_t i = 0; i < ciphertext.size(); i += 2) {
        vector<int> block = {ciphertext[i] - 'A', ciphertext[i+1] - 'A'};
        vector<int> dec = multiply(invKey, block);
        plaintext += char(dec[0] + 'A');
        plaintext += char(dec[1] + 'A');
    }
    return plaintext;
}

int main() {
    string plaintext = "HELP";
    string encrypted = hillEncrypt(plaintext);
    string decrypted = hillDecrypt(encrypted);

    cout << "Plaintext : " << plaintext << endl;
    cout << "Encrypted : " << encrypted << endl;
    cout << "Decrypted : " << decrypted << endl;
    return 0;
}
