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
template<class... A>
void debug(const A&... a){
    ((cout << a << " "), ...);
    cout << "\n";
}
ll n, m, q, k, base = 31;
string s, t; 
ll a[nmax + 5], dp[(int)1e6 + 5], w[nmax + 5];
void init(){

}
int getbit(ll n, ll i){
    return ((n >> i) & 1);
} 
struct node{

};
vector<pll> vec[30];
void solve(){
    cin >> n >> k;
    FOR(i, 1, n){
        ll t, u, v; cin >> t >> u >> v;
        vec[t - 1].push_back({u, v});
    }
    // FOR(i, 1, k){
        
    // }
    FOR(i, 0, k - 1){
        sort(all(vec[i]));
        ROF(j, (int)vec[i].size() - 2, 0){
            vec[i][j].second = min(vec[i][j].second, vec[i][j + 1].second);
        }
    }
    dp[0] = 0;
    FOR(i, 1, nmax) dp[i] = inf;
    FOR(i, 1, (1 << k) - 1){
        FOR(j, 0, k - 1){
            if(getbit(i, j) == 0) continue;
            int prev = i - (1 << j);
            pll x = {dp[prev], 0};
            int id = lower_bound(all(vec[j]), x) - vec[j].begin();
            if(id != vec[j].size()) dp[i] = min(dp[i], vec[j][id].second);
        }
    }
    ll res = (dp[(1 << k) - 1] == inf ? -1 : dp[(1 << k) - 1]);
    cout << res;
}
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    // init();
    // int t; cin >> t;
    // while(t--)
    solve();
    return 0;
}
