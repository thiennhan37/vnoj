#include <bits/stdc++.h>

using namespace std;

#define ll long long 
#define pll pair<ll, ll>
#define FOR(i, a, b) for(ll i = a; i <= b; i++)
#define ROF(i, a, b) for(ll i = a; i >=  b; i--)
#define ldb long double
#define all(v) v.begin(), v.end()
const ll nmax = 1e6, kmax = 1e3;
const ll mod = 1e9 + 7, inf = 2e18;
template<class... A>
void debug(const A&... a){
    ((cout << a << " "), ...);
    cout << "\n";
}
ll n, m, q, k, base = 31;
ll a[nmax + 5];
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
ll rnd(ll l, ll r){
    return l + rng() % (r - l + 1);
}
void solve(){
    n = rnd(1000, 2000);
    cout << n;
}
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    // freopen("test.inp", "r", stdin);
    freopen("test.out", "w", stdout);
    // init();
    // int t; cin >> t;
    // while(t--)
    solve();
    return 0;
}
