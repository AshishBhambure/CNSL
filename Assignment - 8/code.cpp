#include <bits/stdc++.h>
using namespace std;

// Function to perform modular exponentiation: (base^exp) % mod
long long modExp(long long base, long long exp, long long mod) {
    long long result = 1;
    base = base % mod;
    while (exp > 0) {
        if (exp % 2 == 1)
            result = (result * base) % mod;
        exp = exp >> 1;
        base = (base * base) % mod;
    }
    return result;
}

// Function to check if n is prime
bool isPrime(int n) {
    if (n <= 1) return false;
    if (n <= 3) return true;
    if (n % 2 == 0 || n % 3 == 0) return false;
    for (int i = 5; i*i <= n; i += 6)
        if (n % i == 0 || n % (i+2) == 0)
            return false;
    return true;
}

// Function to find a primitive root modulo p
int findPrimitiveRoot(int p) {
    vector<int> factors;
    int phi = p - 1;
    int n = phi;

    // Factorize phi
    for (int i = 2; i*i <= n; i++) {
        if (n % i == 0) {
            factors.push_back(i);
            while (n % i == 0) n /= i;
        }
    }
    if (n > 1) factors.push_back(n);

    // Find the smallest primitive root
    for (int r = 2; r <= p; r++) {
        bool flag = true;
        for (int factor : factors) {
            if (modExp(r, phi / factor, p) == 1) {
                flag = false;
                break;
            }
        }
        if (flag) return r;
    }
    return -1; // Should not happen for prime p
}

int main() {
    int p = 23; 
    cout << "Prime number p: " << p << endl;

    int g = findPrimitiveRoot(p);
    cout << "Primitive root g: " << g << endl;

    int a = 6; // Alice's private key
    int b = 15; // Bob's private key
    cout << "Alice's private key a: " << a << endl;
    cout << "Bob's private key b: " << b << endl;

    long long A = modExp(g, a, p); // Alice's public key
    long long B = modExp(g, b, p); // Bob's public key
    cout << "Alice's public key A: " << A << endl;
    cout << "Bob's public key B: " << B << endl;

    // Step 5: Compute shared secret keys
    long long K_Alice = modExp(B, a, p);
    long long K_Bob = modExp(A, b, p);
    cout << "Alice's shared secret K: " << K_Alice << endl;
    cout << "Bob's shared secret K: " << K_Bob << endl;

    if (K_Alice == K_Bob)
        cout << "Success! " << endl;
    else
        cout << "Error! Keys do not match." << endl;

    return 0;
}
