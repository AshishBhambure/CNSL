// author - Ashish Bhambure | LY CSE | WCE,sangli
#include <bits/stdc++.h>
using namespace std;

#define ashish ios::sync_with_stdio(false); cin.tie(NULL); cout.tie(NULL);
#define ll long long
#define pb push_back
#define mp make_pair
#define fi first
#define se second
#define all(x) x.begin(), x.end()
#define sz(x) (int)x.size()
#define int long long

const ll MOD = 1e9 + 7;

void input(vector<int>& arr) {
    for (int i = 0; i < sz(arr); ++i) {
        cin >> arr[i];
    }
}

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

long long modInverse(long long a, long long m) {
    long long x, y;
    long long g = extendedGCD(a, m, x, y);
    if (g != 1) {
        cerr << "Modular inverse does not exist!\n";
        return -1; 
    }
    return (x % m + m) % m;
}

int getX(vector<int>& a, vector<int> &m , int n){
    long long M = 1;
    for(auto it : m) M *= it;
    
    long long x = 0;

    for(int i = 0; i < n; i++){
        long long Mi = M / m[i];              
        long long MiInv = modInverse(Mi, m[i]); 
        x += a[i] * Mi * MiInv;               
    }

    // Step 3: Final result modulo M
    return (x % M + M) % M;
}

#undef int
int main() {
#define int long long
    // Example: system of congruences
    // x ≡ 2 (mod 3)
    // x ≡ 3 (mod 4)
    // x ≡ 1 (mod 5)

    int n = 3;
    vector<int> a = {2, 3, 1};  
    vector<int> m = {3, 4, 5};  

    int ans = getX(a, m, n);
    cout << "Solution :: X = " << ans << endl;

    return 0;
}
