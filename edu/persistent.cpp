#include <bits/stdc++.h>

using namespace std;

#define ll long long 
#define pll pair<ll, ll>
#define FOR(i, a, b) for(ll i = a; i <= b; i++)
#define ROF(i, a, b) for(ll i = a; i >=  b; i--)
#define ldb long double
#define all(v) v.begin(), v.end()
const int nmax = 2e5 + 5;
const ll mod = 998244353, inf = 2e18;

ll n, m, q, cnt;
ll a[nmax + 5], dp[nmax + 5], root[nmax + 5], par[nmax + 5], up[30][nmax + 5];
bool vt[nmax + 5];
vector<int> g[nmax + 5];
vector<int> path;
struct node{
    int l, r, sum;
};
vector<node> bit;
int update(int old, int l, int r, int pos){
	int id = bit.size();
    bit.push_back(bit[old]);
    bit[id].sum++;
    if(l == r) return id;
	int mid = (l + r) / 2;
    if(pos <= mid){
        bit[id].l = update(bit[id].l, l, mid, pos);
    } 
	else{
        bit[id].r = update(bit[id].r, mid + 1, r, pos);
    } 
	return id;
}

int get(int id, int l, int r, int c){
    if(l == r){
        return bit[id].sum;
    }
	int mid = (l + r) / 2;
    if(c <= mid) return get(bit[id].l, l, mid, c);
    else return get(bit[id].r, mid + 1, r, c);
}
int getLca(int u, int v){
    if(dp[u] > dp[v]) swap(u, v);
    ll d = dp[v] - dp[u];
    ROF(i, 20, 0){
        if((d >> i) & 1){
            v = up[i][v];
        }
    }
    if(u == v) return u;
    ROF(i, 20, 0){
        if(up[i][u] != up[i][v]){
            u = up[i][u];
            v = up[i][v];
        }
    }
    return up[0][u];
}
void dfs(int u, int p){
    par[u] = p;
    root[u] = update(root[p], 1, n, a[u]);
    for(int v : g[u]){
        if(v != p){
            dp[v] = dp[u] + 1;
            dfs(v, u);
        } 
    }
}
void solve(){
    cin >> n >> q;
    vector<int> vec;
    FOR(i, 1, n){
        cin >> a[i];
        vec.push_back(a[i]);
    }
    FOR(i, 2, n){
        int u, v; cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    bit.push_back({0, 0, 0});
    // return;
    dfs(1, 0);
    // return;
    FOR(i, 1, n) up[0][i] = par[i];
    FOR(i, 1, 20){
        for(int j = 1; j <= n; j++){
            up[i][j] = up[i - 1][up[i - 1][j]];
        }
    }
    
    FOR(i, 1, q){
        int u, v, w; cin >> u >> v >> w;
        int p = getLca(u, v);
        ll res = get(root[u], 1, n, w) + get(root[v], 1, n, w) - 2 * get(root[p], 1, n, w) + (a[p] == w);
        cout << (res > 0);
    }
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
