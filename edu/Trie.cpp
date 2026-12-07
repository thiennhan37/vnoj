#include <bits/stdc++.h>

using namespace std;

#define ll long long 
#define pll pair<ll, ll>
#define FOR(i, a, b) for(ll i = a; i <= b; i++)
#define ROF(i, a, b) for(ll i = a; i >=  b; i--)
const int nmax = 3e5 + 5;
const ll mod = 1e9 + 7, inf = 1e9;

ll n, S, D, m;
ll a[nmax + 5], ans[nmax + 5];
vector<int> g[nmax + 5];
vector<ll> vec;
char cc = '0';
int max_child = 2;
int max_len = 30;
struct Trie{
    vector<array<int, 30>> nxt;
    vector<ll> pass, cnt, sum, dp;
    Trie() { newNode(); }
    int newNode(){
        array<int, 30> a;
        a.fill(-1);
        nxt.push_back(a);
        pass.push_back(0); 
        cnt.push_back(0);  
        sum.push_back(0); dp.push_back(0);
        return nxt.size() - 1;
    }
    int walk(const string &s){
        int u = 0;
        FOR(i, 0, s.size() - 1){
            char c = s[i];
            u = nxt[u][c - cc];
            if(u == -1) return -1;
        }
        return u;
    }
    void insert(ll x, const string& s) {
        int u = 0;
        pass[u]++;
        sum[u] += x; dp[u]++;
        for (char ch : s) {
            int c = ch - cc;
            if (nxt[u][c] == -1) {
                int v = newNode();
                nxt[u][c] = v;
            }
            u = nxt[u][c];
            sum[u] += x; dp[u]++;
            pass[u]++;
        }
        cnt[u]++;
    }
    bool find(const string& s){
        int u = walk(s);
        if(u != -1 && cnt[u] > 0) return 1;
        return 0;
    }
    bool del(ll x, const string& s){
        if(!find(s)) return 0;
        int u = 0;
        pass[u]--;
        sum[u] -= x; dp[u]--;
        for(char ch : s){
            int c = ch - cc;
            u = nxt[u][c];
            pass[u]--;            
            sum[u] -= x; dp[u]--;
        }
        cnt[u]--;
        return 1;
    }
};
Trie trie;
string res = "";
ll cnt = 0;
string cv2(ll n){
    string s = "";
    while(n){
        if(n % 2) s += '1';
        else s += '0';
        n /= 2;
    }
    while(s.size() < max_len) s += '0';
    reverse(s.begin(), s.end());
    return s;
}
ll calc_find(int k, ll value){
    int u = 0;
    ll res = 0; 
    ROF(i, max_len - 1, 0){
        int bit = ((value >> i) & 1);
        int v1 = trie.nxt[u][bit ^ 1];
        int v0 = trie.nxt[u][bit ^ 0];
        if(v0 == -1 && v1 == -1) return res;
        if(v1 == -1) u = v0;
        if(v0 == -1){
            res |= (1 << i);
            u = v1;
        } 
        if(v0 != -1 && v1 != -1){
            if(trie.dp[v0] >= k) u = v0;
            else{
                k -= trie.dp[v0];
                u = v1;
                res |= (1 << i);
            }
        }
    }
    return res;
}
ll calc_sum(ll x){
    if(x <= 0) return 0;
    int u = 0;
    ll res = 0;
    ROF(i, max_len - 1, 0){
        int bit = ((x >> i) & 1);
        if(bit && trie.nxt[u][0] != -1) res += trie.sum[trie.nxt[u][0]];
        u = trie.nxt[u][bit];
        if(u == -1) return res;
    }
    if(u != -1) res += trie.sum[u];
    return res;
}
void solve(){
    int cnt = 0;
    cin >> n;
    FOR(i, 1, n){
        int q; cin >> q;
        if(q == 1){
            ll x; cin >> x;
            string s = cv2(x);
            trie.insert(x, s);
            cnt++;
        }
        else if(q == 2){
            ll x; cin >> x;
            string s = cv2(x);
            bool kt = trie.del(x, s);
            if(kt) cnt--;
        }
        else if(q == 3){
            int l, r; cin >> l >> r;
            cout << calc_sum(r) -  calc_sum(l - 1) << "\n";
        }
        else if(q == 4){
            ll k; cin >> k;
            cout << calc_find(k, 0) << "\n";
        }
        else{
            ll x; cin >> x;
            cout << calc_find(cnt, x) << "\n";
        }
    }

}
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    solve();
    return 0;
}