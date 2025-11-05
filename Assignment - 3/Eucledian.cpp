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

int gcd(int a , int b){
    if( a == 0) return b;
    return gcd(b%a,a);
}

#undef int
int main() {
#define int long long
    ashish;
    int g = gcd(2,17);
    cout<<g<<endl;
     

    return 0;
}