#include <bits/stdc++.h>
using namespace std;


long long extendedGCD(long long a, long long b, long long &x, long long &y) {
    if (a == 0) {
        x = 0; 
        y = 1;
        return b;  
    }
    long long x1, y1;
    long long gcd = extendedGCD(b % a, a, x1, y1);

    x = y1 - (b / a) * x1;
    y = x1;

    return gcd;
}

int main() {
    long long a, m;
    cout << "Enter a and m: ";
    cin >> a >> m;

    long long x, y;
    long long g = extendedGCD(a, m, x, y);

    cout << "gcd(" << a << ", " << m << ") = " << g << endl;
    cout << "Coefficients: x = " << x << ", y = " << y << endl;

    if (g == 1) {
        long long modInverse = (x % m + m) % m;
        cout << "Modulo Inverse of " << a << " under mod " << m << " = " << modInverse << endl;
    } else {
        cout << "Inverse does not exist since gcd != 1" << endl;
    }

    return 0;
}
