#include <bits/stdc++.h>
using namespace std;

string prepareText(string text) {
    for (char &c : text) {
        c = toupper(c);
        if (c == 'J') c = 'I';
    }

    string prepared;
    int i = 0;
    while (i < (int)text.size()) {
        char char1 = text[i];
        if (!isalpha(char1)) { 
            i++;
            continue;
        }
        if (i + 1 < (int)text.size()) {
            char char2 = text[i + 1];
            if (!isalpha(char2)) { 
                prepared += char1;
                i++;
                continue;
            }
            if (char1 == char2) {
                prepared += char1;
                prepared += 'X';
                i++;
            } else {
                prepared += char1;
                prepared += char2;
                i += 2;
            }
        } else {
            prepared += char1;
            prepared += 'X';
            i++;
        }
    }
    return prepared;
}

vector<vector<char>> generateKeyMatrix(string key) {
    for (char &c : key) {
        c = toupper(c);
        if (c == 'J') c = 'I';
    }

    vector<char> matrix;
    set<char> used;

    for (char c : key) {
        if (isalpha(c) && !used.count(c)) {
            matrix.push_back(c);
            used.insert(c);
        }
    }

    string alphabets = "ABCDEFGHIKLMNOPQRSTUVWXYZ"; 
    for (char c : alphabets) {
        if (!used.count(c)) {
            matrix.push_back(c);
            used.insert(c);
        }
    }

    vector<vector<char>> mat(5, vector<char>(5));
    int idx = 0;
    for (int r = 0; r < 5; r++) {
        for (int c = 0; c < 5; c++) {
            mat[r][c] = matrix[idx++];
        }
    }
    return mat;
}

pair<int, int> findPos(const vector<vector<char>> &matrix, char ch) {
    for (int r = 0; r < 5; r++) {
        for (int c = 0; c < 5; c++) {
            if (matrix[r][c] == ch) return {r, c};
        }
    }
    return {-1, -1}; 
}

string playfairEncrypt(string plaintext, string key) {
    auto matrix = generateKeyMatrix(key);
    string prepared = prepareText(plaintext);
    string ciphertext = "";

    for (int i = 0; i < (int)prepared.size(); i += 2) {
        char a = prepared[i], b = prepared[i + 1];
        auto [r1, c1] = findPos(matrix, a);
        auto [r2, c2] = findPos(matrix, b);

        if (r1 == r2) {
            ciphertext += matrix[r1][(c1 + 1) % 5];
            ciphertext += matrix[r2][(c2 + 1) % 5];
        } else if (c1 == c2) {
            ciphertext += matrix[(r1 + 1) % 5][c1];
            ciphertext += matrix[(r2 + 1) % 5][c2];
        } else {
            ciphertext += matrix[r1][c2];
            ciphertext += matrix[r2][c1];
        }
    }
    return ciphertext;
}

string playfairDecrypt(string ciphertext, string key) {
    auto matrix = generateKeyMatrix(key);
    string plaintext = "";

    for (int i = 0; i < (int)ciphertext.size(); i += 2) {
        char a = ciphertext[i], b = ciphertext[i + 1];
        auto [r1, c1] = findPos(matrix, a);
        auto [r2, c2] = findPos(matrix, b);

        if (r1 == r2) {
            plaintext += matrix[r1][(c1 - 1 + 5) % 5];
            plaintext += matrix[r2][(c2 - 1 + 5) % 5];
        } else if (c1 == c2) {
            plaintext += matrix[(r1 - 1 + 5) % 5][c1];
            plaintext += matrix[(r2 - 1 + 5) % 5][c2];
        } else {
            plaintext += matrix[r1][c2];
            plaintext += matrix[r2][c1];
        }
    }
    return plaintext;
}

int main() {
    string text, key;

    cout << "Enter text: ";
    getline(cin, text);

    cout << "Enter key: ";
    getline(cin, key);

    string encrypted = playfairEncrypt(text, key);
    string decrypted = playfairDecrypt(encrypted, key);

    cout << "\nEncrypted: " << encrypted;
    cout << "\nDecrypted: " << decrypted << endl;

    return 0;
}
