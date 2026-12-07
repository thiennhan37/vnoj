#include<bits/stdc++.h>
using namespace std;


#define ll long long
#define pii pair<int, int>
#define pll pair<ll, ll>
#define FOR(i, b, c) for(int i = b; i <= c; i++)
#define ROF(i, b, c) for(int i = b; i >= c; i--)
#define all(v) v.begin(), v.end()
const int nmax = 1e4;
const long long mod = 1e9 + 7, inf = 1e18;

int n, m, q; 
int par[nmax + 5], sz[nmax + 5], delta[nmax + 5];
struct edge{
    ll u, v, w; 
};
bool cmp(edge x, edge y){
    return x.w < y.w;
}
void init_dsu(int n){
    FOR(i, 1, n){
        par[i] = i;
        sz[i] = 1;
        delta[i] = 0;
    }
}
int Find(int u){
    if(u == par[u]) return u;
    int p = par[u];
    par[u] = Find(p);
    return par[u];
}
bool Union(int u, int v){
    u = Find(u);
    v = Find(v);
    if(u ==v) return false;
    if(sz[u] > sz[v]) swap(u, v);
    par[u] = v;
    sz[v] += sz[u];
    return true;
}
vector<edge> g;
bool kt2[nmax + 5];
// void dfs(int u){
//     kt2[u] = 1;
//     for(auto [v, w] : g[u]){
//         if(!kt2[v]) dfs(v);
//     }
// }
bool Dsu(int l, int r){
    init_dsu(n);
    FOR(i, l, r){
        Union(g[i].u, g[i].v);
    }
    FOR(i, 1, n){
        if(sz[i] == n) return true;
    }
    return false;
}
ll calc(int left){

    int l = left,  r = m + 1;
    // cout << left << " " << m << "\n";
    while(l < r){
        int mid = (l + r) / 2;
        if(Dsu(left, mid)) r = mid;
        else l = mid + 1;
    }
    // cout << left << " " << l << "\n";
    return l;
}
void solve(){
    
    cin >> n >> m;
    init_dsu(n);
    g.push_back({0, 0, -inf});
    FOR(i, 1, m){
        ll u, v, w; cin >> u >> v >> w;
        g.push_back({u, v, w});
    }
    sort(all(g), cmp);
    // for(auto [u, v, w] : g){
    //     cout << u << " " << v << " " << w << "\n";
    // } 
    // kruskal();
    // dfs(1);
    // FOR(i, 1, n){
    //     if(!kt2[i]){
    //         cout << "NOT FOUND";
    //         return;
    //     }
    // }
    // cout << g.size() << "\n";

    ll res = 1e18;
    FOR(i, 1, m){
        init_dsu(n);
        int cnt = 0;
        int rr = 1;
        for(int j = i; j <= m; j++){
            // cout << j << "\n";
            if(Union(g[j].u, g[j].v)) cnt++;
            if(cnt == (n - 1)){
                rr = j; break;
            }
        }
        if(cnt == n - 1) res = min(res, g[rr].w - g[i].w);
    }
    if(res == inf){
        cout << "NOT FOUND"; return;
    }
    cout << res;
}
int main(){
	ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
//	 int t; cin >> t;
//	 while(t--){
//
//	 }
	solve();

	
	return 0;
}