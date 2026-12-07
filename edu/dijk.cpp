#include<bits/stdc++.h>
using namespace std;

#define ll long long
#define pii pair<int, int>
#define pll pair<ll, ll>
#define FOR(i, b, c) for(int i = b; i <= c; i++)
#define ROF(i, b, c) for(int i = b; i >= c; i--)
#define all(v) v.begin(), v.end()
const int nmax = 1e6;
const long long mod = 1e9 + 7, inf = 1e18;

ll n, m, q, k;
int bit[nmax + 5];
// pos, tight, cnt, sum
ll dp[600][600];
vector<pll> adj[nmax + 5];
bool vt[nmax + 5];
void dijkstra(int s) {
    FOR(i, 1, n) vt[i] = 0;
    dp[s][s] = 0;
    priority_queue<pll, vector<pll>, greater<pll>> pq;
    pq.push({0, s});
    
    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();

        if (vt[u]) continue; // Skip if this is not the shortest distance
        vt[u] = 1;
        for (auto [v, w] : adj[u]) {
            if (dp[s][u] + w < dp[s][v]) {
                dp[s][v] = dp[s][u] + w;
                pq.push({dp[s][v], v});
            }
        }
    }
}
void init(){
    FOR(i, 0, 500){
        FOR(l, 0, 500){
            dp[i][l] = inf;
        } 
    }
}
int main(){
    ios_base::sync_with_stdio(0); cin.tie(0);
    init();
    cin >> n >> q >> m;
    vector<int> vec;
    FOR(i, 1, q){
        int x; cin >> x;
        vec.push_back(x);
    }
    FOR(i, 1, m){
        int u, v, w;
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }
    
    FOR(i, 1, n){
        dijkstra(i);
    }
    ll res = inf, ans = 0;
    FOR(i, 1, n){
        ll tmp = 0;
        FOR(j, 0, q - 1){
            tmp += dp[i][vec[j]];
        }
        if (tmp < res) {
            res = tmp;
            ans = i;
        }
    }
    cout << ans << endl;
    return 0;
}
