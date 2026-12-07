#include <bits/stdc++.h>

using namespace std;

#define ll long long 
#define pll pair<ll, ll>
#define FOR(i, a, b) for(ll i = a; i <= b; i++)
#define ROF(i, a, b) for(ll i = a; i >=  b; i--)
#define all(vec) vec.begin(), vec.end()
const int nmax = 2e5 + 5, smax = 2005;
const ll inf = 1e18, mod = 1e9 + 7;

ll n, m, target, d;
ll dp[smax + 5][2][2][2010], vt[smax + 5][2][2][2010];
ll pw[2005];
vector<int> digit;
ll sz;
void init(){
    FOR(i, 0, smax)
        FOR(j, 0, 2)
            FOR(k, 0, 2)
                FOR(l, 0, 2000)
                //     FOR(m, 0, 60) 
                        dp[i][j][k][l] = vt[i][j][k][l] = 0;

}
ll get(int pos, bool tight, bool isNum, int sum){
    if(pos == sz){
        // cout << pos << "\n";
        return dp[pos][tight][isNum][sum] = ((sum % m) == 0);
    } 
    if(vt[pos][tight][isNum][sum] && !tight) return dp[pos][tight][isNum][sum];
    vt[pos][tight][isNum][sum] = 1;
    ll res = 0;
    int limit = tight ? digit[pos] : 9;
    // int id = sz - pos;
    FOR(i, 0, limit){
        if(pos == 0 &&  i == 0) continue;
//    	cout << "d: " << d << "\n";
        bool newTight = tight && (i == limit);
        bool isNewNum = isNum || (i > 0);
        if(isNewNum){
            if((i == d) && (pos % 2 == 0)) continue;
            if((i != d) && (pos % 2 == 1)) continue;
        }

        // if(i == prev && isNum) continue;
        // cout << "in for " << i << "\n";
//        cout << pos << " " << i << "\n";

        int newSum = (sum + i * pw[sz - pos - 1] % m) % m;
        
        res = (res + get(pos + 1, newTight, isNewNum, newSum)) % mod;
    }
    if(tight) return res;
    vt[pos][tight][isNum][sum] = 1;
    return dp[pos][tight][isNum][sum] = res;
}
void cv_int(ll x){
    // init();
    digit.clear();
    while(x){
        digit.push_back(x % 10);
        x /= 10;
    }
}
void cv_str(string &s){
    digit.clear();
//    while(digit.size() < smax - s.size()) digit.push_back(0);
    for(char x : s){
        digit.push_back(x - '0');
    }
//    digit.push_back(0);
//    reverse(all(digit));
}

ll g(string x){
    ll sum = 0;
    FOR(i, 1, sz){
        int dd = x[i - 1] - '0';
        if((dd == d) && (i % 2 == 1)) return 0;
        if((dd != d) && (i % 2 == 0)) return 0;
        sum = (sum + dd * pw[sz - i] % m) % m;
    }
    return (sum % m == 0);
}
ll calc(string x){
    if(x == "0") return 0;
    cv_str(x);
//    for(int x : digit) cout << x << " "; cout << "\n";
    
    return get(0, 1, 1, 0);
}
void test(ll l, ll r){
    for(int i = l; i <= r; i+= 10){
        cout << calc(to_string(i)) << " ";
    }
}
void solve(){
    
    cin >> m >> d;
    string l, r; cin >> l >> r;
//    cout << m << " " << d << " " << l << " " << r << "\n";
    sz = l.size();
//    cout << sz << " ";
    pw[0] = 1 % m;
    FOR(i, 1, 2000) pw[i] = (pw[i - 1] * 10) % m;
//    FOR(i, 1, 10) cout << pw[i] << " ";
//    cout << "\n";
//    cout << calc(r); 
//	calc(l);
//     cout << calc(r) << " " <<  calc(l) << "\n";
    // test(96, 96);
     cout << (calc(r) - calc(l) + g(l) + mod) % mod << "\n";

    // cout << calc(x - 1);
     
}
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL); cout.tie(0);
    // #ifndef ONLINE_JUNGLE
    // freopen("in.txt", "r", stdin);
    // freopen("out.txt", "w", stdout);
    // #endif
    solve();

    



    return 0;
}