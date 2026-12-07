#include<bits/stdc++.h>
using namespace std;


#define ll long long
#define ldb long double
#define fi first 
#define se second
#define pii pair<int, int>
#define pll pair<ll, ll>
#define vii vector<vector<int>>
#define all(v) v.begin(), v.end()
#define FOR(i, b, c) for(ll i = b; i <= c; i++)
#define ROF(i, b, c) for(ll i = b; i >= c; i--)
const int nmax = 1e6, kmax = 2e3;
long long mod = 1e9 + 7, inf = 1e18;

ll n, m, q;
ll a[nmax + 5], lazy[4 * nmax + 5];
struct node{
    bool ok;
    ll cs;
    friend node operator + (node x, node y){
        node res;
        res.ok = 1; res.cs = -1;
        if(!x.ok && !y.ok){
            if(x.cs == -2 || y.cs == -2){
                res.ok = 0;
                res.cs = (x.cs == -2 ? y.cs : x.cs);
            }
            if(x.cs == y.cs){
                res.ok = 0;
                res.cs = x.cs;
            }
            
        }
        return res;
    }
};
node bit[4 * nmax + 5];
void build(int id, int l, int r){
    if (l == r) {
        bit[id].ok = 0;
        bit[id].cs = a[l] % m;
        return;
    }
    int mid = (l + r) / 2;
    build(id * 2, l, mid);
    build(id * 2 + 1, mid + 1, r);
    bit[id] = bit[id * 2] + bit[id * 2 + 1];
}
void push(int id) {
    if (lazy[id] != 0) {
        ll val = lazy[id];

        if(!bit[id * 2].ok) bit[id * 2].cs = (bit[id * 2].cs + val) % m;
        if(!bit[id * 2 + 1].ok) bit[id * 2 + 1].cs = (bit[id * 2 + 1].cs + val) % m;

        lazy[id * 2] = (lazy[id * 2] + val) % m;
        lazy[id * 2 + 1] = (lazy[id * 2 + 1] + val) % m;

        lazy[id] = 0;
    }
}
void update(int id, int l, int r, int u, int v, ll val){
	if(v < l || r < u) return;
	if(u <= l && r <= v){
		if(!bit[id].ok) bit[id].cs = (bit[id].cs + val) % m;
        lazy[id] = (lazy[id] + val) % m;
		return;
	}
	int mid = (l + r) / 2;
    push(id);
	update(id * 2, l, mid, u, v, val);
	update(id * 2 + 1, mid + 1, r, u, v, val);
	bit[id] = (bit[id * 2] +  bit[id * 2 + 1]);
}

node get(int id, int l, int r, int u, int v){

	if(v < l || r < u) return {0, -2};
	if(u <= l && r <= v) return bit[id];
    push(id);
	int mid = (l + r) / 2;
	node s1 = get(id * 2, l, mid, u, v);
	node s2 = get(id * 2 + 1, mid + 1, r, u, v);
	return s1 + s2;
}
int main(){
	ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    // freopen("BAI3.INP", "r", stdin);
    // freopen("BAI3.OUT", "w", stdout);
    cin >> n >> q >> m;
    FOR(i, 1, n){
        cin >> a[i];
    } 
    build(1, 1, n);
    FOR(i, 1, q){
        int t; cin >> t;
        int l, r; cin >> l >> r;
        if(t == 1){
            ll val; cin >> val;
            update(1, 1, n, l, r, val);
        }
        else{
            node res = get(1, 1, n, l, r);
            // cout << res.ok << " " << res.cs << " ";
            cout << (res.ok ? "YES\n" : "NO\n");
        }
    }



    

	return 0;
}
