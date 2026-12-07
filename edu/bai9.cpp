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
const int smax = 20;
ll n, m, q, k, N;
int bit[nmax + 5];
// pos, tight, cnt, sum
ll dp[smax + 5][10][200][200];
bool vt[smax + 5][10][200][200];

vector<int> digit;
ll Pow(ll a, ll n){
    ll res = 1;
    while(n){
        if(n % 2 == 1) res = res * a;
        a = a * a; n /= 2;
    }
    return res;
}
void init(){
    fact[0] = 1;
    FOR(i, 1, nmax) fact[i] = (fact[i - 1] * i) % mod;
    ifact[nmax] = Pow(fact[nmax], mod - 2);
    ROF(i, nmax, 1){
        ifact[i - 1] = ifact[i] * i % mod;
    }
}
ll Comb(ll n, ll k){
    if(k > n) return 0; 
    return fact[n] * ifact[k] % mod * ifact[n - k] % mod;
}
ll Per(ll n, ll k){
    if(k > n) return 0; 
    return fact[n] * ifact[n - k] % mod;
}
ll isPrime[nmax + 5], minPrime[nmax + 5], euler[nmax + 5], mb[nmax + 5];
void snt(){
    mb[1] = 1;
    FOR(i, 2, nmax){
        isPrime[i] = 1;
        euler[i] = i;
        mb[i] = 1;
    }
    for(int i = 2; i <= nmax; i++){
        if(isPrime[i]){
            minPrime[i] = i;
            for(int j = i; j <= nmax; j += i){
                isPrime[j] = 0;
                if(minPrime[j] == 0) minPrime[j] = i;
                euler[j] *= (i - 1);
                euler[j] /= i;
                if(j % (i * i) == 0){
                    mb[j] = 0;
                }
                else{
                    if(mb[j] == 1) mb[j] = -1;
                    else if(mb[j] == -1) mb[j] = 1; 
                }
            }
        }
    }
}

ll sieveOnSeg(ll l, ll r){
    if(l > r) return 0;
    vector<bool> kt(r - l + 1, 1);
    for(ll x : vec){
        for(ll j = max(x * x, (l + x - 1) / x * x); j <= r; j += x){
             kt[j - l] = 0;
        }
    }
    if(l == 1) kt[0] = 0;
    ll res = 0;
    FOR(i, 0, kt.size() - 1) res += kt[i];
    return res;
}

void init(){
    FOR(i, 0, smax){
        FOR(j, 0, 10){
            FOR(k, 0, 200){
                FOR(l, 0, 200){
                    dp[i][j][k][l] = 0;
                    vt[i][j][k][l] = 0;
                }

            } 
        }

    } 
}
bool is_valid(ll n){
    ll temp = 0;
    while(n){
        temp += (n % 10);
        n /= 10;
    }
    return is_prime[temp];
}
ll get(int pos, ll carry, ll sumX, ll sumY){
    if(pos == digit.size()){
        if(carry != 0) return 0;
        // cout << "test : " << cnt << " " << is_prime[cnt]<< "\n";
        return (is_prime[sumX] && is_prime[sumY]);
    }
    if(vt[pos][carry][sumX][sumY]){
        return dp[pos][carry][sumX][sumY];
    } 
    vt[pos][carry][sumX][sumY] = 1;

    ll res = 0;
    // int limit = tight ? digit[pos] : 9;
    FOR(x, 0, 9){
        FOR(y, 0, 9){
            ll curDigit = (x + 2 * y + carry) % 10;
            ll newCarry = (x + 2 * y + carry) / 10;
            if(curDigit != digit[pos]) continue;
            ll newSumX = sumX + x;
            ll newSumY = sumY + y;
            res += get(pos + 1, newCarry, newSumX, newSumY);
        }
    }
    return dp[pos][carry][sumX][sumY] = res;
}
void init_dp_num(ll x){
    while(x){
        digit.push_back(x % 10);
        x /= 10;
    }
    // while(digit.size() <= smax) digit.push_back(0);
    // reverse(all(digit));

}
void init_dp_str(string x){
    digit.clear();

    for(char c : x){
        digit.push_back(c - '0');
    }
}
ll calc(ll x){
    if(x <= 0) return 0;
    init();
    digit.clear();
    // cout << x << "\n";
    init_dp_num(x);

    // for(auto v : digit) cout << v; cout << "\n";
    // cout << digit.size() << "\n";

    // return 1;
    return get(0, 0, 0, 0);
}
int main(){
    ios_base::sync_with_stdio(0); cin.tie(0);
    snt();
    ll rt; cin >> rt; 
    cout << calc(rt);
    
    

    // cout << calc(24);
    return 0;
}
