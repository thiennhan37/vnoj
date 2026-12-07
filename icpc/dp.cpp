#include <bits/stdc++.h>

using namespace std;

#define ll long long 
#define pll pair<ll, ll>
#define FOR(i, a, b) for(ll i = a; i <= b; i++)
#define ROF(i, a, b) for(ll i = a; i >=  b; i--)
const int nmax = 1e6 + 5;
const ll mod = 1e9 + 7, inf = 1e18;

int n,m;
ll bit[nmax + 5][10];
ll a[nmax + 5];
void update(int i, int type, ll val){
    while (i <= n){
        bit[i][type] = max(bit[i][type], val);
        i += (i & -i);
    }
    
}
ll get(int i, int type){
    ll res = -inf;
    while(i > 0){
        res = max(res, bit[i][type]);
        i -= (i & -i);
    }
    return res;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL); 
    // #ifndef ONLINE_JUNGLE
    // freopen("in.txt", "r", stdin);
    // freopen("out.txt", "w", stdout);
    // #endif

    // 0: mua
    cin >> n;
    FOR(i, 1, n){
        FOR(j, 0, 1) bit[i][j] = -inf;
    }
    FOR(i, 1, n) cin >> a[i];
    update(1, 1, a[1]);
    update(1, 0, 0);
    FOR(i, 2, n){
        ll t1 = get(i - 1, 1), t2 = get(i - 1, 0);
        ll buyValue = t1 - a[i];
        ll soldValue = t2 + a[i];
        // cout << buyValue << " " << soldValue << "\n";
        if(t1 != -inf) update(i, 0, buyValue);
        if(t2 != -inf) update(i, 1, soldValue);
        // cout << get(i, 0) << " " << get(i, 1) << "\n";
    }
    ll res = get(n, 0);
    if(res <= 0) cout << "Lo nang roi!";
    else cout << res;
    

    



    return 0;
}