#include<bits/stdc++.h>
using namespace std;

#define ll long long
#define pii pair<int, int>
#define pll pair<ll, ll>
#define FOR(i, b, c) for(int i = b; i <= c; i++)
const int nmax = 2e5;
const long long mod = 1e9 + 7, inf = 1e18;

int n, m;
vector<pll> g[nmax + 5];
ll dp[nmax + 5][2], a[nmax + 5], b[nmax + 5];
void dfs(int u, int p){
	dp[u][0] = dp[u][1] = 1;
	for(auto [v, w] : g[u]){
		if(v != p){
			dfs(v, u);
			ll tmp = w * (a[v] + 1) % mod;
			b[u] = (b[u] - tmp * tmp % mod + mod) % mod;
			a[u] = (a[u] + tmp) % mod;
		}
	}
	b[u] = (b[u] + a[u] * a[u] % mod) * (ll)(5e8 + 4) % mod;
}
void solve(){
	cin >> n;
	FOR(i, 1, n - 1){
		ll u, v, w; cin >> u >> v >> w;
		g[u].push_back({v, w}); g[v].push_back({u, w});
	}
	dfs(1, 0);
	ll res = 0;
	FOR(i, 1, n){
		res = (res + a[i] + b[i]) % mod;
	}
	cout << res;
}
int main(){
	ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	solve();
	return 0;
}
