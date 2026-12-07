#include<iostream>
using namespace std;

#define FOR(i, a, b) for (int i = (a), _b = (b); i <= _b; i++)
#define FORD(i, b, a) for (int i = (b), _a = (a); i >= _a; i--)
#define REP(i, n) for (int i = 0, _n = (n); i < _n; i++)

#define ALL(v) (v).begin(), (v).end()

#define left   ___left
#define right   ___right
#define fi   first
#define se   second

template<class X, class Y>
    bool maximize(X &x, const Y &y) {
        if (x < y) {
            x = y;
            return true;
        } else return false;
    }

template<class X, class Y>
    bool minimize(X &x, const Y &y) {
        if (x > y) {
            x = y;
            return true;
        } else return false;
    }

const int BASE = 256;
const int MOD = (int)1e9 + 2277;

#define MAX   1000100
char s[MAX];
int n;
int hs[MAX], pw[MAX + 1];

void init(void) {
    scanf("%s", s + 1);
    n = strlen(s + 1);

    pw[0] = 1;
    FOR(i, 1, MAX) pw[i] = 1LL * pw[i - 1] * BASE % MOD;
    FOR(i, 1, n) hs[i] = (hs[i - 1] + 1LL * s[i] * pw[i - 1]) % MOD;
}

int getHash(int l, int r) {
    int tmp = hs[r] - hs[l - 1];
    if (tmp < 0) tmp += MOD;
    return 1LL * tmp * pw[MAX - l + 1] % MOD;
}

int main(void) {
    init();
    while (true) {
        int l, r; cin >> l >> r;
        cout << getHash(l, r) << "\n";
    }

    return 0;
}
