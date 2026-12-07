#include <bits/stdc++.h>

using namespace std;

#define ll long long 
#define pll pair<ll, ll>
#define FOR(i, a, b) for(ll i = a; i <= b; i++)
#define ROF(i, a, b) for(ll i = a; i >=  b; i--)
#define ldb long double
#define all(v) v.begin(), v.end()
const ll nmax = 2e5, kmax = 1e3;
const ll mod = 1e9 + 7, inf = 2e18;

ll n, m, q, k, base = 31, p, baseVec = 2003;
string s, t;
template<class... A>
void debug(const A&... a){
    ((cout << a << " "), ...);
    cout << "\n";
}
ll a[nmax + 5];
ll Pow(ll a, ll n){
    ll res = 1;
    while(n){
        if(n % 2 == 1) res = (res * a) % mod;
        a = (a * a) % mod; n /= 2;
    }
    return res;
}
ll h[nmax + 5], dv[nmax+ 5], rh[nmax + 5];
ll get(int l, int r){
    if(l > r) return 0;
    return (h[r] - h[l - 1] * dv[r - l + 1] % mod + mod) % mod;
}
ll rget(int rl, int rr){
    int l = n - rr + 1;
    int r = n - rl + 1;
    if(l > r) return 0;
    return (rh[r] - rh[l - 1] * dv[r - l + 1] % mod + mod) % mod;
}
bool check(ll x, ll y){
    ll sl = x - 1, sr = n - y;
    if(sl + sr <= 0) return 0;
    ll u = (get(y + 1, n)  + get(1, x - 1) * dv[sr] ) % mod;
    ll v = (rget(1, x - 1) + rget(y + 1, n) * dv[sl]) % mod;
    
    // debug(x, y, u, v);
    return (u == v);
}
void init(){
    dv[0] = 1;
    FOR(i, 1, nmax) dv[i] = (dv[i - 1] * base) % mod;
}
void solve(){
    cin >> n;
    
}
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);
    // freopen("INCOME.INP", "r", stdin);
    // freopen("INCOME.OUT", "w", stdout);
    init();
    // int t; cin >> t;
    // while(t--)
    solve();
    return 0;
}
