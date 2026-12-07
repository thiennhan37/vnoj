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
const int nmax = 1e3, kmax = 50;
long long mod = 1e9 + 7, inf = 1e18;
const ll MOD = 1e9 + 7;
const ll BASE = 31;
// ll a[nmax + 5];
int n, m, p, q;
ll sum[20], pp[20];
int main(){
	ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    // freopen("BAI3.INP", "r", stdin);
    // freopen("BAI3.OUT", "w", stdout);

    pp[0] = 1;
    FOR(i, 1, 18) pp[i] = pp[i - 1] * 10;
    sum[1] = 9;
    FOR(i, 2, 17){
        sum[i] = sum[i - 1] + (pp[i] - pp[i - 1]) * i;
        // cout << sum[i] - 1e18 << " ";
    }
    // cout << "\n";
	int t; cin >> t;
	while(t--){
        ll x; cin >> x;
        ll cnt = 1, ss = 0;
        while(sum[cnt] < x){
            cnt++;
        }
        // cout << cnt << " ";
        // cnt--;
        ll rest = x - sum[cnt - 1];
        ll dem = rest / cnt - (rest % cnt == 0);
        ll cur = pp[cnt - 1] + dem;
        rest = rest - dem * cnt;
        // cout << cur << " " << rest << "\n";
        string s = to_string(cur);
        cout << s[rest - 1] << "\n";
    }



	return 0;
}
