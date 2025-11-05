#include <bits/stdc++.h>
using namespace std;

vector<int> createOrder(string key) {
    string sortedKey = key;
    sort(sortedKey.begin(), sortedKey.end());

    vector<int> order;
    for (char ch : key) {
        int pos = find(sortedKey.begin(), sortedKey.end(), ch) - sortedKey.begin() + 1;
        order.push_back(pos);
    }
    return order;
}

string rowColumnEncrypt(string plaintext, string key) {
    int keyLen = key.size();
    vector<int> order = createOrder(key);

    plaintext.erase(remove(plaintext.begin(), plaintext.end(), ' '), plaintext.end());

    int rows = (plaintext.size() + keyLen - 1) / keyLen;
    vector<vector<char>> matrix(rows, vector<char>(keyLen, 'X'));

    int index = 0;
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < keyLen; c++) {
            if (index < plaintext.size()) {
                matrix[r][c] = plaintext[index++];
            }
        }
    }

    string ciphertext = "";
    for (int num = 1; num <= keyLen; num++) {
        int col = find(order.begin(), order.end(), num) - order.begin();
        for (int r = 0; r < rows; r++) {
            ciphertext += matrix[r][col];
        }
    }
    return ciphertext;
}

string rowColumnDecrypt(string ciphertext, string key) {
    int keyLen = key.size();
    vector<int> order = createOrder(key);

    int rows = ciphertext.size() / keyLen;
    vector<vector<char>> matrix(rows, vector<char>(keyLen));

    int index = 0;
    for (int num = 1; num <= keyLen; num++) {
        int col = find(order.begin(), order.end(), num) - order.begin();
        for (int r = 0; r < rows; r++) {
            matrix[r][col] = ciphertext[index++];
        }
    }

    string plaintext = "";
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < keyLen; c++) {
            plaintext += matrix[r][c];
        }
    }

    while (!plaintext.empty() && plaintext.back() == 'X') {
        plaintext.pop_back();
    }

    return plaintext;
}

int main() {
    string plaintext = "ZEBR";
    string key = "ABC";

    string ciphertext = rowColumnEncrypt(plaintext, key);
    cout << "Encrypted: " << ciphertext << endl;

    string decrypted = rowColumnDecrypt(ciphertext, key);
    cout << "Decrypted: " << decrypted << endl;

    return 0;
}
