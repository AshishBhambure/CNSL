#include <bits/stdc++.h>
using namespace std;

string rail_fence_encrypt(string text, int key) {
    vector<vector<char>> rail(key, vector<char>(text.length(), '\n'));

    bool dir_down = false;
    int row = 0, col = 0;

    for (char ch : text) {
        if (row == 0 || row == key - 1)
            dir_down = !dir_down;

        rail[row][col++] = ch;

        row += dir_down ? 1 : -1;
    }

    string result="";
    for (int i = 0; i < key; i++) {
        for (int j = 0; j < text.length(); j++) {
            if (rail[i][j] != '\n')
                result.push_back(rail[i][j]);
        }
    }
    return result;
}

string rail_fence_decrypt(string cipher, int key) {
    vector<vector<char>> rail(key, vector<char>(cipher.length(), '\n'));

    // Mark the places
    bool dir_down;
    int row = 0, col = 0;

    for (int i = 0; i < cipher.length(); i++) {
        if (row == 0)
            dir_down = true;
        if (row == key - 1)
            dir_down = false;

        rail[row][col++] = '*';

        row += dir_down ? 1 : -1;
    }

    int index = 0;
    for (int i = 0; i < key; i++) {
        for (int j = 0; j < cipher.length(); j++) {
            if (rail[i][j] == '*' && index < cipher.length()) {
                rail[i][j] = cipher[index++];
            }
        }
    }

    string result;
    row = 0, col = 0;
    for (int i = 0; i < cipher.length(); i++) {
        if (row == 0)
            dir_down = true;
        if (row == key - 1)
            dir_down = false;

        if (rail[row][col] != '*')
            result.push_back(rail[row][col++]);

        row += dir_down ? 1 : -1;
    }

    return result;
}


int main() {
    string plaintext = "ASHISHBHAMBURE";
    int key = 3;

    string ciphertext = rail_fence_encrypt(plaintext, key);
    cout << "Encrypted: " << ciphertext << endl;

    string decrypted = rail_fence_decrypt(ciphertext, key);
    cout << "Decrypted: " << decrypted << endl;

    return 0;
}
