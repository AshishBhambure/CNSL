// attack@530
// megabook

#include <bits/stdc++.h>
using namespace std;

class PlayfairCipher {
private:
    char matrix[6][6];
    map<char, pair<int,int>> pos;

    void generateMatrix(string key) {
        string alphabet = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
        transform(key.begin(), key.end(), key.begin(), ::toupper);

        string used;
        for (char c : key) {
            if (isalnum(c) && used.find(c) == string::npos) {
                used.push_back(c);
            }
        }
        for (char c : alphabet) {
            if (used.find(c) == string::npos) used.push_back(c);
        }

        int k = 0;
        for (int i=0;i<6;i++) {
            for (int j=0;j<6;j++) {
                matrix[i][j] = used[k];
                pos[used[k]] = {i,j};
                k++;
            }
        }
    }

    string prepareText(string text) {
        transform(text.begin(), text.end(), text.begin(), ::toupper);
        string result;
        for (char c : text) if (isalnum(c)) result += c;

        string prepared;
        for (size_t i=0;i<result.size();i++) {
            prepared.push_back(result[i]);
            if (i+1 < result.size() && result[i] == result[i+1]) prepared.push_back('X');
        }
        if (prepared.size() % 2 != 0) prepared.push_back('X');
        return prepared;
    }

string processPair(char a, char b, bool encrypt=true) {
    pair<int,int> p1 = pos[a];
    pair<int,int> p2 = pos[b];
    int r1 = p1.first, c1 = p1.second;
    int r2 = p2.first, c2 = p2.second;
    char first, second;

    if (r1 == r2) { 
        first = matrix[r1][(c1 + (encrypt?1:-1) + 6)%6];
        second = matrix[r2][(c2 + (encrypt?1:-1)
             + 6)%6];
    } else if (c1 == c2) { 
        first = matrix[(r1 + (encrypt?1:-1) + 6)%6][c1];
        second = matrix[(r2 + (encrypt?1:-1) + 6)%6][c2];
    } else { 
        first = matrix[r1][c2];
        second = matrix[r2][c1];
    }
    return string() + first + second;
}

public:
    PlayfairCipher(string key) { generateMatrix(key); }

    void displayMatrix() {
        cout << "Playfair Matrix (6x6):\n";
        for (int i=0;i<6;i++) {
            for (int j=0;j<6;j++) cout << matrix[i][j] << " ";
            cout << "\n";
        }
    }

    string encrypt(string plaintext) {
        string text = prepareText(plaintext);
        cout << "\n--- Encryption Steps ---\n";
        string ciphertext;
        for (size_t i=0;i<text.size();i+=2) {
            string pairEncrypted = processPair(text[i], text[i+1], true);
            cout << "Pair " << text[i] << text[i+1] << " -> " << pairEncrypted << "\n";
            ciphertext += pairEncrypted;
        }
        return ciphertext;
    }

    string decrypt(string ciphertext) {
        cout << "\n--- Decryption Steps ---\n";
        string plaintext;
        for (size_t i=0;i<ciphertext.size();i+=2) {
            string pairDecrypted = processPair(ciphertext[i], ciphertext[i+1], false);
            cout << "Pair " << ciphertext[i] << ciphertext[i+1] << " -> " << pairDecrypted << "\n";
            plaintext += pairDecrypted;
        }
        if (!plaintext.empty() && plaintext.back() == 'X') plaintext.pop_back();
        return plaintext;
    }
};

int main() {
    string key = "MEGABOOK";
    string plaintext = "TRANSFER512";

    PlayfairCipher cipher(key);
    cipher.displayMatrix();

    string encrypted = cipher.encrypt(plaintext);
    cout << "\nCiphertext: " << encrypted << "\n";

    string decrypted = cipher.decrypt(encrypted);
    cout << "\nDecrypted text: " << decrypted << "\n";

    return 0;
}