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
vector<ll> vec;
char cc = '0';
int max_child = 2;
int max_len = 30;
struct Trie{
    vector<array<int, 3>> nxt;
    vector<ll> pass, cnt, idl, idr;
    Trie() { newNode(); }
    int newNode(){
        array<int, 3> a;
        a.fill(-1);
        nxt.push_back(a);
        pass.push_back(0); 
        cnt.push_back(0);  
        idl.push_back(1e9); idr.push_back(0); 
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
    void insert(ll id, const string& s) {
        int u = 0;
        pass[u]++;
        idl[u] = min(idl[u], id);
        idr[u] = max(idr[u], id);
        for (char ch : s) {
            int c = ch - cc;
            if (nxt[u][c] == -1) {
                int v = newNode();
                nxt[u][c] = v;
            }
            u = nxt[u][c]; pass[u]++;
            idl[u] = min(idl[u], id);
            idr[u] = max(idr[u], id);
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
        for(char ch : s){
            int c = ch - cc;
            u = nxt[u][c];
            pass[u]--;            
        }
        cnt[u]--;
        return 1;
    }

    // void dfs(int u){
    //     dp[u] = cnt[u];
    //     FOR(i, 0, 26){
    //         int v = nxt[u][i];
    //         if(v != -1){
    //             dfs(v);
    //             dp[u] += dp[v];
    //         }
    //     }
    // }
};
Trie trie;
string cv2(ll n){
    string s = "";
    while(n){
        if(n % 2) s += '1';
        else s += '0';
        n /= 2;
    }
    while(s.size() <= max_len) s += '0';
    reverse(s.begin(), s.end());
    return s;
}
ll calc(ll u, int base, ll x){
    if(base < 0 || u == -1) return 0;
    ll res = 0;
    ROF(i, base, 0){
        int bit = (x >> i) & 1;
        int v0 = trie.nxt[u][bit];
        int v1 = trie.nxt[u][bit ^ 1];
        // cout << v0 << " " << v1 << "\n";
        if(v0 != -1){
            u = v0;
        }
        else{
            u = v1;
            res |= (1 << i);
        }
    }
    return res;
}
ll get(int base, int subtree){
    if(base < 0 | subtree == -1) return 0;
    ll u = subtree;
    ll res = 0;
    // ROF(i, base, 0){
        int v0 = trie.nxt[u][0];
        int v1 = trie.nxt[u][1];
        // cout << v0 << " " << v1 << "\n";
        if(v0 == -1 && v1 == -1) return res;
        if(v0 == -1) return get(base - 1, v1);
        if(v1 == -1) return get(base - 1, v0);
        else{ 
            if(trie.idr[v0] - trie.idl[v0] >= trie.idr[v1] - trie.idl[v1]) swap(v0, v1);
            ll x1 = trie.idl[v1]; ll y1 = trie.idr[v1];
            ll x0 = trie.idl[v0]; ll y0 = trie.idr[v0];
            res += get(base - 1, v1) + get(base - 1, v0);
            ll min_xor = inf;
            FOR(i, x0, y0){
                // cout << "a[i]: " << i << " " << a[i] << " " << v0 << " " << v1 << " " << x1 << " " << y1 << "\n";
                ll tmp = calc(v1, base - 1, a[i]);
                if(min_xor > tmp){
                    min_xor = tmp;
                }
            }
            // cout << "min_xor: " << min_xor << "\n";
            res += (min_xor | (1 << base));
        }
    // }
    return res;
}
void solve(){
    cin >> n;
    FOR(i, 1, n){
        cin >> a[i];
    }
    sort(a + 1, a + n + 1);
    FOR(i, 1, n) trie.insert(i, cv2(a[i]));
    // cout << trie.nxt.size() << "\n";
    // FOR(i, 0, trie.nxt.size() - 1){
        // cout << i << " " << trie.idl[i] << " " << trie.idr[i] << " " << trie.nxt[i][0] << " " << trie.nxt[i][1] << "\n";
    // }
    // return;
    // cout << calc(28, 2 , 0);
    cout << get(max_len, 0);
}
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    solve();
    return 0;
}