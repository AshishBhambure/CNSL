#include <iostream>
#include <string>
using namespace std;

string caesarEncrypt(const string &plaintext, int shift) {
    string ciphertext = "";

    for (char ch : plaintext) {
        if (isalpha(ch)) { 
            char offset = isupper(ch) ? 'A' : 'a';
            ciphertext += char((ch - offset + shift) % 26 + offset);
        } else {
            ciphertext += ch; 
        }
    }
    return ciphertext;
}

string caesarDecrypt(const string &ciphertext, int shift) {
    return caesarEncrypt(ciphertext, -shift);
}

int main() {
    string text;
    int shift;

    cout << "Enter text: ";
    getline(cin, text);

    cout << "Enter shift value: ";
    cin >> shift;

    string encrypted = caesarEncrypt(text, shift);
    string decrypted = caesarDecrypt(encrypted, shift);

    cout << "\nEncrypted: " << encrypted;
    cout << "\nDecrypted: " << decrypted << endl;

    return 0;
}
