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

ll n, m, q, r, base = 31, p, baseVec = 2003;
ll a[nmax + 5];
vector<int> g[nmax + 5];
void init(){
    
}
template<class... A>
void debug(const A&... a){
    ((cout << a << " "), ...);
    cout << "\n";
}
int getbit(ll x, ll i){
    return ((x >> i) & 1);
}
ll bit[nmax + 5];
void update(int i, ll val){
    if(i == 0) return;
    while (i <= nmax){
        bit[i] += val;
        i += (i & -i);
    }
}
ll get(int i){
    ll res = 0;
    while(i > 0){
        res += bit[i];
        i -= (i & -i);
    }
    return res;
}
struct node{
    ll sum = 0, mx = 0;
    friend node operator + (node x, node y){
        node res = {x.sum + y.sum, max(x.mx, y.mx)};
        return res;
    }
};
node seg[4 * nmax + 5];
vector<int> path = {0};
// int in[nmax + 5], out[nmax + 5];
// int timer = 0;
int par[nmax + 5], dp[nmax + 5];
void dfs(int u, int p){
    par[u] = p;
    dp[u] = dp[p] + 1;
    for(int v : g[u]){
        if(v != p){
            dfs(v, u);
        }
    }
}
void upTrau(int u, int v, ll val){
    if(dp[u] > dp[v]) swap(u, v);
    while(dp[v] != dp[u]){
        a[v] %= val;
        v = par[v];
    }
    if(u == v){
        a[u] %= val;
        return;
    }
    while(u != v){
        a[u] %= val; u = par[u];
        a[v] %= val; v = par[v];
    }
    a[u] %= val;
}
void build(int id, int l, int r){
    if (l == r) {
        int dinh = l;
        seg[id] = {a[dinh], a[dinh]};
        return;
    }
    int mid = (l + r) / 2;
    build(id * 2, l, mid);
    build(id * 2 + 1, mid + 1, r);
    seg[id] = seg[id * 2] + seg[id * 2 + 1];
}
void update(int id, int l, int r, int u, int v, ll val){
	if(v < l || r < u) return;
    if(seg[id].mx < val) return;
    if(l == r){
        // debug("seg upd", l, r, val);
        update(seg[id].sum, -1);
        seg[id] = {seg[id].sum % val, seg[id].mx % val};
        update(seg[id].sum, 1);
        return;
    }
	int mid = (l + r) / 2;
    // push(id);
	update(id * 2, l, mid, u, v, val);
	update(id * 2 + 1, mid + 1, r, u, v, val);
	seg[id] = (seg[id * 2] +  seg[id * 2 + 1]);
}

node get(int id, int l, int r, int u, int v){
	if(v < l || r < u) return {0, 0};
	if(u <= l && r <= v) return seg[id];
    // push(id);
	int mid = (l + r) / 2;
	node s1 = get(id * 2, l, mid, u, v);
	node s2 = get(id * 2 + 1, mid + 1, r, u, v);
	return s1 + s2;
}

void solve(){
    cin >> n >> q;
    FOR(i, 1, n){
        cin >> a[i];
        update(a[i], 1);
    }
    FOR(i, 1, n - 1){
        int u, v; cin >> u >>v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    if(n <= 5000){
        // debug("nahn");
        dfs(1, 0);
        FOR(i, 1, q){
            ll l, r, w; cin >> l >> r >> w;
            upTrau(l, r, w);
            ll res = 0;
            FOR(j, 1, n) res += a[j] % i;
            cout << res << "\n";
        }
    }
    else{
        build(1, 1, n);
        FOR(i, 1, q){
            ll l, r, w; cin >> l >> r >> w;
            if(l > r) swap(l, r);
            update(1, 1, n, l, r, w);
            ll res = get(1, 1, n, 1, n).sum; 
            // debug(res);
            for(ll j = 1; j * i <= nmax; j++){
                int l = j * i;
                int r = min(nmax, (j + 1) * i - 1);
                // debug(j, l, r, get(l - 1), get(r));
                res -= 1LL * (get(r) - get(l - 1)) * i * j;
            }
            cout << res << "\n";
        }
    }
    

}
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL); cout.tie(0);
    // freopen("PINE.INP", "r", stdin);
    // freopen("PINE.OUT", "w", stdout);
    init();
    // int t; cin >> t;
    // while(t--)
    solve();
    return 0;
}
