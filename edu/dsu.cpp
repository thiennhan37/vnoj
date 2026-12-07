#include<bits/stdc++.h>
using namespace std;

#define ll long long
#define pii pair<int, int>
#define pll pair<ll, ll>
#define FOR(i, b, c) for(int i = b; i <= c; i++)
#define ROF(i, b, c) for(int i = b; i >= c; i--)
const int nmax = 1e6;
const long long mod = 1e9 + 7, inf = 1e18;

int n, m, q;
int bit[nmax + 5];
bool kt[nmax + 5];
int par[nmax + 5], sz[nmax + 5];
ll delta[nmax + 5], lazy[nmax + 5];
void init(int n){
    FOR(i, 1, n){
        par[i] = i;
        sz[i] = 1;
        delta[i] = 0;
        lazy[i] = 0;
    }
}
int Find(int x){
    if(x == par[x]) return x;
    int p = par[x];
    int root = Find(p);
    delta[x] += delta[p];
    par[x] = root;
    return root;
}
void add(int x, ll val){
    x = Find(x);
    lazy[x] += val;
}

void Union(int x, int y){
    x = Find(x); y = Find(y);
    if(x == y) return;
    if(sz[x] > sz[y]) swap(x, y);
    par[x] = y;
    sz[y] += sz[x];
    delta[x] = lazy[x] - lazy[y];
}
ll get(int x){
    int root = Find(x);
    return lazy[root] + delta[x];
}
int main(){
    ios_base::sync_with_stdio(0); cin.tie(0);
    cin >> n >> q;
    init(n);
    while(q--){
        string t; cin >> t;
        if(t == "join"){
            int x, y; cin >> x >> y;
            Union(x, y);
        }
        else if(t == "add"){
            ll x, val; cin >> x >> val;
            add(x, val);
        }
        else{
            int x; cin >> x;
            cout << get(x) << "\n";
        }
    }
    
    return 0;
}
