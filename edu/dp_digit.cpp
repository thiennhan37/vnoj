#include<bits/stdc++.h>
using namespace std;

#define ll long long
#define pii pair<int, int>
#define pll pair<ll, ll>
#define FOR(i, b, c) for(int i = b; i <= c; i++)
#define ROF(i, b, c) for(int i = b; i >= c; i--)
#define all(v) v.begin(), v.end()
const int nmax = 1e6;
const long long mod = 1e9 + 7, inf = 1e18;

ll n, m, q, k;
struct node{
    ll sum[10] = {0}, cnt = 0;
    friend node operator + (node x, node y){
        x.cnt += y.cnt;
        FOR(i, 0, 9) x.sum[i] += y.sum[i];
        return x;
    }
    friend node operator - (node x, node y){
        x.cnt -= y.cnt;
        FOR(i, 0, 9) x.sum[i] -= y.sum[i];
        return x;
    }
    void show(){
        FOR(i, 0, 9) cout << sum[i] << " ";
        cout << "\n";
    }
};
const int smax = 10;
node dp[smax + 5][2][2];
bool vt[smax + 5][2][2];
vector<int> digit;
void init(){
    FOR(i, 0, smax)
        FOR(j, 0, 2)
            // FOR(l, 0, 195)
                FOR(k, 0, 2){
                    dp[i][j][k] = node();
                    vt[i][j][k] = 0;
                }
}
ll rr = 0;
node get(int pos, bool tight, bool st){
    if(pos == digit.size()){
        node res = node();
        res.cnt = 1;
        return res;
    }
    if(vt[pos][tight][st] && !tight) return dp[pos][tight][st];
    node res = node();
    int limit = tight ? digit[pos] : 9;
    FOR(i, 0, limit){
        bool newTight = (i == limit) && tight;
        bool newSt = st || (i > 0);
        node tmp = get(pos + 1, newTight, newSt);
        res = res + tmp;
        if(newSt) res.sum[i] += tmp.cnt;
    }
    if(tight) return res;
    vt[pos][tight][st] = 1;
    return dp[pos][tight][st] = res;
}
void init_dp_num(ll x){
    while(x){
        digit.push_back(x % 10);
        x /= 10;
    }
    while(digit.size() < smax) digit.push_back(0);
    reverse(all(digit));
}
void init_dp_str(string x){
    ROF(i, x.size() - 1, 0) digit.push_back(x[i] - '0');
    while(digit.size() < smax) digit.push_back(0);
    reverse(all(digit));
}
node calc(ll x){
    rr = 0;
    if(x < 0) return node();
    digit.clear();
    init_dp_num(x);
    node res = get(0, 1, 0);
    return res;
}
int main(){
    ios_base::sync_with_stdio(0); cin.tie(0);
    while(1){
        ll u, v; cin >> u >> v;
        if(u > v) swap(u, v);
        if(!u && !v) break;
        node x = calc(v);
        node y = calc(u - 1);
        node res = x - y;
        res.show();
    }


    return 0;
}
