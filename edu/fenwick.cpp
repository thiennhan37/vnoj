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
ll Pow(ll a, ll n, ll m){
    ll res = 1;
    while(n){
        if(n % 2 == 1) res = (res * a) % m;
        n /= 2; a = (a * a) % m; 
    }
    return res % m;
}
ll bit[nmax + 5];
void update(int i, ll val){
    while (i <= n)
    {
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
ll calc(int left, ll cnt){
    int l = left, r = n + 1;
    while(l < r){
        int mid = (l + r) / 2;
        if(get(mid) >= cnt) r = mid;
        else l = mid + 1;
    }
    if(l == n + 1) return -1;
    return l;
}
bool kt[nmax + 5];
int main(){
    ios_base::sync_with_stdio(0); cin.tie(0);
    // cin >> n >> q;
    // FOR(i, 1, n + 1) update(i, 1);
    // while(q--){
    //     char t; cin >> t;
    //     if(t == '-'){
    //         int x; cin >> x;
    //         kt[x]= 1;
    //         update(x, -1);
    //     }
    //     else{
    //         int x; cin >> x;
    //         // cout 
    //         int temp = get(x);
    //         // cout << x << " " <<  temp << "\n";
    //         if(!kt[x]) cout << x << "\n";
    //         else cout << calc(x, temp + 1) << "\n";
    //     }
    // }
    ll x = 1;
    FOR(i , 1, 32) x *= 2;
    cout << log10(x);
    return 0;
}
