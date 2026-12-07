#include <bits/stdc++.h>
using namespace std;
#define ll long long 
#define pll pair<ll, ll>
#define FOR(i, a, b) for(ll i = a; i <= b; i++)
#define ROF(i, a, b) for(ll i = a; i >=  b; i--)
#define ldb long double
#define all(v) v.begin(), v.end()
const int nmax = 1e6 + 5;
const ll mod = 1e9 + 7, inf = 2e18;

ll n, m, q, k;
ll a[nmax + 5];
vector<int> g[nmax + 5];

ll dx[4] = {-1, 0, 1, 0};
ll dy[4] = {0, -1, 0, 1};
template<class... A> 
void debug(const A&... a){
    ((cout << a << " "), ...);
    cout << "\n";
}
void init(){
}
vector<int> path = {0};
int in[nmax + 5], out[nmax + 5];
int timer = 0;
struct node{
    ll val = -1;
    bool kt = 0;
    friend node operator + (node x, node y){
        node res = {-1, 0};
        if(x.kt && y.kt){
            if(x.val == -2 || y.val == -2 || x.val == y.val){
                res.kt = 1; 
                res.val = (x.val != -2 ? x.val : y.val);
            }
        }
        return res;
    }
};
ll cnt[nmax + 5], ans[nmax + 5], big[nmax + 5], sz[nmax + 5];
ll sum, maxColor;

void dfs(int u, int p){
    in[u] = ++timer;
    path.push_back(u);
    sz[u] = 1;
    for(int v : g[u]){
        if(v != p){
            dfs(v, u);
            if(sz[big[u]] < sz[v]) big[u] = v;
            sz[u] += sz[v];
        }
    }
    out[u] = timer;
}
void add_color(int c){
    cnt[c]++;
    if(cnt[c] > maxColor){
        maxColor = cnt[c];
        sum = c;
    }
    else if(cnt[c] == maxColor){
        sum += c;
    }
}
void dfs_lazy(int u, int p, bool keep){
    for(int v : g[u]){
        if(v != p && v != big[u]){
            dfs_lazy(v, u, false);
        }
    }
    if(big[u]){
        dfs_lazy(big[u], u, true);
    }
    add_color(a[u]);
    for(int v : g[u]){
        if(v != p && v != big[u]){
            FOR(i, in[v], out[v]){
                add_color(a[path[i]]);
            }
        }
    }
    ans[u] = sum;
    if(keep == 0){
        FOR(i, in[u], out[u]){
            cnt[a[path[i]]]--;
        }
        maxColor = 0;
        sum = 0;
    }
    
}
void solve(){
    cin >> n ;
    FOR(i, 1, n){
        cin >> a[i];
    }
    FOR(i, 1, n - 1){
        int u, v; cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    } 
    dfs(1, 0);
    dfs_lazy(1, 0, 1);
    FOR(i, 1, n) cout << ans[i] << " ";
} 
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    init();
    // int t; cin >> t;
    // while(t--)
    solve();
    return 0;
}