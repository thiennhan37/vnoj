#include <iostream>
#include <algorithm>
#include <math.h>
#include <vector>
#include <string.h>
#include <set>
#include <map>
#include <queue>

#define FOR(i, a, b) for (int i = (a), _b = (b); i <= _b; i++)
#define FORD(i, b, a) for (int i = (b), _a = (a); i >= _a; i--)
#define REP(i, n) for (int i = 0, _n = (n); i < _n; i++)
#define FORE(i, v) for (__typeof((v).begin()) i = (v).begin(); i != (v).end(); i++)
#define ALL(v) (v).begin(), (v).end()
#define IS_INF(x) (std::isinf(x))
#define IS_NAN(x) (std::isnan(x))
#define fi first
#define se second
#define MASK(i) (1LL << (i))
#define BIT(x, i) (((x) >> (i)) & 1)
#define div ___div
#define prev ___prev
#define left ___left
#define right ___right
#define __builtin_popcount __builtin_popcountll
#define ll long long
using namespace std;

//------------------------------------//

#define MAX_DIGITS 15

const int base = (int)1e9;

struct bignum
{
    int numDigits;
    int digits[MAX_DIGITS];

    bignum(ll x = 0)
    {
        numDigits = 0;
        memset(digits, 0, sizeof(digits));
        if (x == 0)
        {
            numDigits = 1;
            return;
        }
        while (x > 0)
        {
            digits[numDigits++] = x % base;
            x /= base;
        }
    }


    void operator+=(const bignum &other)
    {
        int carry = 0;
        REP(i, max(numDigits, other.numDigits))
        {
            int sum = digits[i] + other.digits[i] + carry;
            digits[i] = sum % base;
            carry = sum / base;
        }

        numDigits = max(numDigits, other.numDigits);

        if (carry > 0)
            digits[numDigits++] = 1;
    }

    bignum operator+(const bignum &other) const
    {
        bignum res = *this;
        res += other;
        return res;
    }

    void operator-=(const bignum &other)
    {
        int carry = 0;
        REP(i, max(numDigits, other.numDigits))
        {
            digits[i] -= other.digits[i];
            if (digits[i] < 0)
            {
                digits[i] += base;
                carry = 1;
            }
            else
                carry = 0;
        }
        while (digits[numDigits - 1] == 0 && numDigits > 1)
            numDigits--;
    }

    bignum operator-(const bignum &other) const
    {
        bignum res = *this;
        res -= other;
        return res;
    }

    void operator*=(const bignum &other)
    {
        bignum res;
        res.numDigits = numDigits + other.numDigits;

        REP(i, numDigits)
        REP(j, other.numDigits)
        {
            ll prod = (ll)digits[i] * other.digits[j];
            int carry = prod / base;
            res.digits[i + j] += prod % base;
            if (res.digits[i + j] >= base)
            {
                res.digits[i + j] -= base;
                carry++;
            }
            res.digits[i + j + 1] += carry;
        }

        while (res.numDigits > 1 && res.digits[res.numDigits - 1] == 0)
            res.numDigits--;
        *this = res;
    }

    bignum operator*(const bignum &other) const
    {
        bignum res = *this;
        res *= other;
        return res;
    }

    void operator/=(const bignum &divisor)
    {
        bignum res;
        res.numDigits = numDigits - divisor.numDigits + 1;

        bignum current;

        FORD(i, numDigits - 1, 0)
        {
            current *= bignum(base);
            current += bignum(digits[i]);
            while (current >= divisor)
            {
                current -= divisor;
                res.digits[i] += 1;
            }
        }

        while (res.numDigits > 1 && res.digits[res.numDigits - 1] == 0)
            res.numDigits--;
        *this = res;
    }

    bignum operator/(const bignum &divisor) const
    {
        bignum res = *this;
        res /= divisor;
        return res;
    }

    bool operator>=(const bignum &other)
    {
        if (numDigits > other.numDigits)
            return true;
        if (numDigits < other.numDigits)
            return false;
        FORD(i, numDigits - 1, 0)
        {
            if (digits[i] > other.digits[i])
                return true;
            if (digits[i] < other.digits[i])
                return false;
        }
        return true;
    }

    string to_string() const
    {
        string res;
        REP(i, numDigits)
        {
            int temp = digits[i];
            REP(j, 9)
            {
                res.push_back(temp % 10 + '0');
                temp /= 10;
            }
        }

        while (res.size() > 1 && res.back() == '0')
            res.pop_back();
        reverse(ALL(res));
        return res;
    }
};
istream &operator>>(istream &is, bignum &b)
{
    string s;
    is >> s;

    if (s == "0")
        return is;

    reverse(ALL(s));

    b = 0;
    b.numDigits = ((int)s.size() + 8) / 9;

    REP(i, b.numDigits)
    FORD(j, 8, 0)
    {
        int pos = 9 * i + j;
        int dig = pos < (int)s.size() ? s[pos] - '0' : 0;
        b.digits[i] = 10 * b.digits[i] + dig;
    }

    return is;
}

bignum a;
bignum b;

int main()
{
    cin >> a;
    cin >> b;
    cout << a.to_string() << "\n" << (a / b).numDigits << '\n';
    return 0;
}
