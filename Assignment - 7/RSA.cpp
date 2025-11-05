// Author: Ashish Bhambure | WCE Sangli | LY CSE

#include <bits/stdc++.h>
using namespace std;
#define ll long long

ll gcd(ll a, ll b) {
    if (b == 0) return a;
    return gcd(b, a % b);
}

ll powerMod(ll a, ll b, ll m) {
    ll res = 1;
    a %= m;
    while (b > 0) {
        if (b & 1)
            res = (res * a) % m;
        a = (a * a) % m;
        b >>= 1;
    }
    return res;
}

ll modInverse(ll e, ll phi) {
    ll t1 = 0, t2 = 1, r1 = phi, r2 = e;
    while (r2 > 0) {
        ll q = r1 / r2;
        ll t = t1 - q * t2;
        t1 = t2;
        t2 = t;
        ll r = r1 - q * r2;
        r1 = r2;
        r2 = r;
    }
    if (t1 < 0) t1 += phi;
    return t1;
}

int main() {
    ll p = 61, q = 53;

    ll n = p * q;            
    ll phi = (p - 1) * (q - 1);

    ll e = 17; 
    if (gcd(e, phi) != 1) {
        cout << "e and phi(n) are not coprime!" << endl;
        return 0;
    }

    ll d = modInverse(e, phi);

    cout << "Public Key: (" << e << ", " << n << ")" << endl;
    cout << "Private Key: (" << d << ", " << n << ")" << endl;

    ll m;
    cout << "\nEnter message (integer < " << n << "): ";
    cin >> m;

    ll c = powerMod(m, e, n);
    cout << "Encrypted Cipher: " << c << endl;

    ll decrypted = powerMod(c, d, n);
    cout << "Decrypted Message: " << decrypted << endl;

    return 0;
}
