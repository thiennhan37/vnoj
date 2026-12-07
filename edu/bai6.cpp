#include<bits/stdc++.h>
using namespace std;


#define ll long long
#define pii pair<int, int>
#define pll pair<ll, ll>
#define FOR(i, b, c) for(int i = b; i <= c; i++)
#define ROF(i, b, c) for(int i = b; i >= c; i--)
const int nmax = 1e5;
const long long mod = 1e9 + 7, inf = 1e18;

int n, m;
struct node{
    int c0 = 1, c1 = 0;
    friend node operator + (node x, node y){
        node tmp;
        tmp.c0 = x.c0 + y.c0;
        tmp.c1 = x.c1 + y.c1;
        return tmp;
    }
    void Swap(){
        swap(c0, c1);
    }
};
node s[4 * nmax + 5];
int lazy[4 * nmax + 5];
void push(int id){
    if(lazy[id] % 2 == 1){
        int tmp = s[id * 2].c0;
        s[id * 2].c0 = s[id * 2].c1;
        s[id * 2].c1 = tmp;
        tmp = s[id * 2 + 1].c0;
        s[id * 2 + 1].c0 = s[id * 2 + 1].c1;
        s[id * 2 + 1].c1 = tmp;

    }
    lazy[id * 2] += lazy[id];
    lazy[id * 2 + 1] += lazy[id];
    lazy[id] = 0;
}
void build(int id, int l, int r){
    if(l == r){
        s[id].c0 = 1;
        s[id].c1 = 0;
        return;
    }
    int mid = (l + r) / 2;
    build(id * 2, l, mid);
    build(id * 2 + 1, mid + 1, r);
    s[id] = s[id * 2] + s[id * 2 + 1];
}
void update(int id, int l, int r, int u, int v){
	if(v < l || r < u) return;
	if(u <= l && r <= v){
        int tmp = s[id].c0;
        s[id].c0 = s[id].c1;
        s[id].c1 = tmp;
        lazy[id]++;
        return;
    }
    int mid = (l + r) / 2;
    push(id);
    update(id * 2, l, mid, u, v);
    update(id * 2 + 1, mid + 1, r, u, v);
    s[id] = s[id * 2] + s[id * 2 + 1];
}
node get(int id, int l, int r, int u, int v){
    if(v < l || r < u) return {0, 0};
    if(u <= l && r <= v) return s[id];
    int mid = (l + r) / 2;
    push(id);
    node s1 = get(id * 2, l, mid, u, v);
    node s2 = get(id * 2 + 1, mid + 1, r, u, v);
    return s1 + s2;
}
void solve(){
    cin >> n;
    build(1, 1, n);
	// string s; cin >> s;
	// ll Hash = 31, res = 0;
	// for(int i = 0; i < s.size(); i++){
	// 	res = (res * Hash % mod + (s[i] - 'a' + 1)) % mod;
	// }
	// cout << res;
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