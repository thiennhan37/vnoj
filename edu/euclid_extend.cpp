#include <bits/stdc++.h>

using namespace std;

#define ll long long 
#define pll pair<ll, ll>
#define FOR(i, a, b) for(ll i = a; i <= b; i++)
#define ROF(i, a, b) for(ll i = a; i >=  b; i--)
#define ldb long double
#define all(v) v.begin(), v.end()
const int nmax = 2e5 + 5;
const ll mod = 1e9 + 7, inf = 2e18;

ll n, m, q;
ll a[nmax + 5], b[nmax + 5], diff[nmax + 5], d[nmax + 5];
ll fact[nmax + 5];
bool vt[nmax + 5];
vector<int> g[nmax + 5];
ll Pow(ll a, ll n){
    ll res = 1;
    while(n){
        if(n % 2 == 1) res = (res * a);
        a = (a * a); n /= 2;
    }
    return res;
}
void init(){}
ll Euclid(ll a, ll b, ll &x, ll &y){
    if(b == 0){
        x = 1; y = 0;
        return a;
    }
    ll q = a / b;
    ll r = a % b;
    ll x1 = 0, y1 = 0;
    ll d = Euclid(b, r, x1, y1);
    x = y1;
    y = x1 - q * y1;
    return d;
}
ll floor_div(ll a, ll b) { // b > 0
    return a >= 0 ? a / b : (a - b + 1) / b;
}

ll ceil_div(ll a, ll b) {  // b > 0
    return a >= 0 ? (a + b - 1) / b : a / b;
}

ll solve() {
    ll a, b, c;
    cin >> a >> b >> c;
    ll xl, xr, yl, yr;
    cin >> xl >> xr >> yl >> yr;

    if (xl > xr || yl > yr) return 0;

    c = -c; // Đưa về dạng ax + by = c

    // Chuẩn hóa a >= 0, b >= 0 để không phải đổi chiều bất đẳng thức
    if (a < 0) {
        a = -a;
        swap(xl, xr); xl = -xl; xr = -xr;
    }
    if (b < 0) {
        b = -b;
        swap(yl, yr); yl = -yl; yr = -yr;
    }

    // Trường hợp đặc biệt: a == 0 hoặc b == 0
    if (a == 0 && b == 0) {
        return (c == 0) ? (xr - xl + 1) * (yr - yl + 1) : 0;
    }
    if (a == 0) {
        if (c % b != 0) return 0;
        ll y = c / b;
        return (yl <= y && y <= yr) ? (xr - xl + 1) : 0;
    }
    if (b == 0) {
        if (c % a != 0) return 0;
        ll x = c / a;
        return (xl <= x && x <= xr) ? (yr - yl + 1) : 0;
    }

    // Trường hợp tổng quát: a > 0, b > 0
    ll x0 = 0, y0 = 0;
    ll d = Euclid(a, b, x0, y0);
    if (c % d != 0) return 0;

    // Chú ý tránh tràn số nếu c / d * x0 lớn (có thể dùng __int128 nếu cần)
    x0 *= (c / d);
    y0 *= (c / d);

    ll step_x = b / d; // > 0
    ll step_y = a / d; // > 0

    // xl <= x0 + k * step_x <= xr  <=>  ceil((xl - x0)/step_x) <= k <= floor((xr - x0)/step_x)
    ll lx = ceil_div(xl - x0, step_x);
    ll rx = floor_div(xr - x0, step_x);

    // yl <= y0 - k * step_y <= yr  <=>  ceil((y0 - yr)/step_y) <= k <= floor((y0 - yl)/step_y)
    ll ly = ceil_div(y0 - yr, step_y);
    ll ry = floor_div(y0 - yl, step_y);

    ll lt = max(lx, ly);
    ll rt = min(rx, ry);

    return max(0LL, rt - lt + 1);
}
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    init();
    // int t; cin >> t;
    // while(t--)
    cout << solve();
    return 0;
}