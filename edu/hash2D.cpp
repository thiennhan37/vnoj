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

#define MAX   1010
char arr[MAX][MAX];
int numRow, numCol;
int pw[MAX * MAX + 1];
int sum[MAX][MAX];

int getID(int r, int c) {
    return (r - 1) * numCol + c;
}

void process(void) {
    scanf("%d%d", &numRow, &numCol);
    FOR(i, 1, numRow) scanf("%s", arr[i] + 1);

    pw[0] = 1;
    FOR(i, 1, MAX * MAX) pw[i] = 1LL * pw[i - 1] * BASE % MOD;
    FOR(i, 1, numRow) FOR(j, 1, numCol)
        sum[i][j] = (sum[i - 1][j] + sum[i][j - 1] - sum[i - 1][j - 1] + 1LL * arr[i][j] * pw[getID(i, j)] + MOD) % MOD;
}

int getHash(int top, int bot, int left, int right) {
    if (top > bot || left > right) return 0;
    int tmp = (sum[bot][right] - sum[top - 1][right] - sum[bot][left - 1] + sum[top - 1][left - 1]) % MOD;
    if (tmp < 0) tmp += MOD;
    return 1LL * tmp * pw[MAX * MAX - getID(top, left)] % MOD;
}

int main(void) {
    process();
    while (true) {
        int top, bot, left, right; cin >> top >> bot >> left >> right;
        cout << getHash(top, bot, left, right) << endl;
    }
}
