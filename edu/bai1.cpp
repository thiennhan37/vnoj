#include <bits/stdc++.h>

using namespace std;

#define ll long long 
#define pll pair<ll, ll>
#define FOR(i, a, b) for(ll i = a; i <= b; i++)
#define ROF(i, a, b) for(ll i = a; i >=  b; i--)
const int nmax = 1e6 + 5;

int n,m ; 
ll d;
ll b[nmax + 5], a[nmax + 5];
vector<int> g[nmax + 5];
int cur = 0;
const ll MOD = 1e9 + 7;
ll fact[nmax + 5], ifact[nmax + 5];

// Hàm lũy thừa nhanh (a^b) % MOD bằng vòng lặp while
ll power(ll a, ll b) {
    ll res = 1;
    a %= MOD;
    while (b > 0) {
        if (b & 1) res = (res * a) % MOD;
        a = (a * a) % MOD;
        b >>= 1;
    }
    return res;
}

// Tiền xử lý giai thừa (fact) và nghịch đảo giai thừa (ifact) trong O(N)
void init_fact() {
    fact[0] = 1;
    ifact[0] = 1;
    FOR(i, 1, nmax) {
        fact[i] = (fact[i - 1] * i) % MOD;
    }
    ifact[nmax] = power(fact[nmax], MOD - 2);
    ROF(i, nmax - 1, 1) {
        ifact[i] = (ifact[i + 1] * (i + 1)) % MOD;
    }
}

// Hàm tính tổ hợp nCk % MOD trong O(1)
ll nCr(int n, int k) {
    if (k < 0 || k > n) return 0;
    return fact[n] * ifact[k] % MOD * ifact[n - k] % MOD;
}

bool dp[nmax + 5];
ll k;
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t; cin >> t;
    while(t--){
        cin >> n;
        ll res = 0;
        FOR(i, 1, n){
            cin >> a[i]; res ^= a[i];
        }
        cout << (res != 0 ?  "first\n" : "second\n");
    }


    



    return 0;
}