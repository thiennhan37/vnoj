#include<bits/stdc++.h>
using namespace std;

#define ll long long
#define ldb long double
#define pii pair<int, int>
#define pll pair<ll, ll>
#define FOR(i, a, b) for(int i = a; i <= b; i++)
#define ROF(i, b, c) for(int i = b; i >= c; i--)
#define all(vec) vec.begin(), vec.end()
const int nmax = 5e5;
const long long mod = 1e9 + 7, inf = 2e18;

ll n, m, k; 
ll a[nmax + 5][15], s[4 *nmax + 5];
ll lt[nmax + 5], rt[nmax + 5];
ll dp[nmax + 5];
struct matrix{
	ll n, m; 
	vector<vector<ll>> vec;
	matrix(ll n = 0, ll m = 0){
		this->n = n;
		this->m = m;
		vec.assign(n + 1, vector<ll>(m + 1, inf));
	};
	matrix plus(matrix a, matrix b){
		matrix res = matrix(a.n, b.m);
		FOR(i, 1, a.n){
			FOR(j, 1, b.m){
				FOR(k, 1, a.m){
					res.vec[i][j] = min(res.vec[i][j],  a.vec[i][k] + b.vec[k][j]);
				}
			}
		}
		return res;
	}
	void show(){
		for(auto x : vec){
			for(auto y : x){
				cout << y << " ";
			}
			cout << "\n";
		}
		cout << "\n";
	}
};
matrix base, cs;
matrix Pow(matrix a, ll n){
	matrix res = cs;
	while(n){
		if(n % 2 == 1) res = res.plus(res, a);
		a = a.plus(a, a);
		n /= 2;
	}
	return res;
}
ll calc(ll k){
	matrix res = Pow(base, k);
	return (res.vec[1][n] != inf ? res.vec[1][n] : -1);
}
int main(){
	ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	// freopen("CHONDOI.INP", "r", stdin);
	// freopen("CHONDOI.OUT", "w", stdout);

	// cs = matrix(6, 6);
	cin >> n >> m >> k;
	base = matrix(n, n);
	FOR(i, 1, m){
		ll u, v, w; cin >> u >> v >> w;
		base.vec[u][v] = min(base.vec[u][v], w);
		// base.vec[v][u] = 1;
	}
	cs = matrix(n, n);
	FOR(i, 1, n) cs.vec[i][i] = 0;
	// cs.show(); 
	cout << calc(k);

	

	

	
	return 0;
}
