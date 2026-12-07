#include<bits/stdc++.h>
using namespace std;

#define ll long long
#define pii pair<int, int>
#define pll pair<ll, ll>
#define FOR(i, b, c) for(int i = b; i <= c; i++)
#define ROF(i, b, c) for(ll i = b; i >= c; i--)
const int nmax = 2e5;
const long long mod = 1e9 + 7, inf = 1e18;
const int LOG = 20;
int n, m, q;
vector<int> g[nmax + 5];
bool vt[nmax + 5];
ll dp[nmax + 5][2], a[nmax + 5], d[nmax + 5];
int in[nmax + 5], out[nmax + 5], up[nmax + 5][LOG + 5];
int cnt = 0;
ll bit[8 * nmax + 5];
ll arr[2 * nmax + 5], par[nmax + 5];
void dfs(int u, int p){
    in[u] = ++cnt;
    arr[cnt] = u;
    vt[u] = 1;
    up[u][0] = p;
    par[u] = p;
    for(int v : g[u]){
        if(!vt[v]){
            // if(u == 3) cout << u << " " << d[u] << "\n";
            d[v] = d[u] + 1;
            dfs(v, u);
        } 
    }
    out[u] = ++cnt;
    arr[cnt] = u;
}
void init_lca(){
    for(int j = 1; j <= 20; j++){
        FOR(i, 1, n) up[i][j] = up[up[i][j - 1]][j - 1];
    }
}
int lca(int u, int v){
    if(d[u] > d[v]) swap(u, v);
    int diff = d[v] - d[u];
    // cout << u << " " << v << " " << diff << " "<< "\n";
    FOR(i, 0, LOG){
        if((diff >> i) & 1){
            v = up[v][i];
        } 
    }
    if(u == v) return u;
    ROF(i, LOG, 0){
        if(up[u][i] != up[v][i]){
            u = up[u][i];
            v = up[v][i];
        }
    }
    return up[u][0];
}
void update(int i, ll val){
    while(i <= 2 * n){
        bit[i] += val;
        i += (i & -i);
    }
}
ll getFen(int i){
    ll res = 0;
    while(i > 0){
        res += bit[i];
        i -= (i & -i);
    }
    return res;
}
ll get(int u, int v){
    return getFen(v) - getFen(u - 1);
}
struct node{
    ll u, v, w;
};
node ss[nmax + 5];
ll calc(int u, int v){
    ll getU = get(in[1], in[u]);
    ll getV = get(in[1], in[v]);
    int x = lca(u, v);
    ll getLca = get(in[1], in[x]);
    // cout << u << " " << getU << "\n";
    // cout << v << " " << getV << "\n";
    // cout << x << " " << getLca << "\n";
    return getU + getV - 2 * getLca;
}
void upd(int id, ll val){
    // ll id, val; cin >> id >> val;
    int u = ss[id].u;
    ll tmp = val - a[u];
    // cout << u << " " << a[u] << "\n";
    update(in[u], tmp);
    update(out[u], -tmp);
    a[u] = val;
}
void solve(){
    
	
    cin >> n;
    // FOR(i, 1, n) cin >> a[i];
	FOR(i, 2, n){
		ll u, v, w; cin >> u >> v >> w;
        ss[i - 1] = {u, v, w};
		g[u].push_back(v); g[v].push_back(u);
	}
    
    // build(1, 1, 2 * n);
    dfs(1, 0);
    init_lca();
    a[1] = 0;
    FOR(i, 1, n - 1){
        ll u = ss[i].u, v = ss[i].v, w = ss[i].w;
        if(par[u] != v) swap(u, v);
        ss[i].u = u; ss[i].v = v;
        a[u] = w; 
    }
    FOR(i, 1, n) update(in[i], a[i]);
    FOR(i, 1, n) update(out[i], -a[i]);
    // FOR(i, 1, 2 * n) cout << arr[i] << " ";
    // cout << calc(3, 8) << "\n";
    // cout << "\n";
    // return;
    cin >> q;
    FOR(i, 1, q){
        int t; cin >> t;
        if(t == 1){
            ll id, val; cin >> id >> val;
            upd(id, val);
        }
        else{
            ll u, v; cin >> u >> v;
            // cout << i << ": ";
            cout << calc(u, v) << "\n"; 
        }
    }

    // upd(4, 108);
    // upd(1, 107);
    // cout << calc(1, 2) << " " << calc(3, 1) << "\n";
} 
int main(){
	ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	solve();
	return 0;
}
