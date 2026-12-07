#include <bits/stdc++.h>
using namespace std;

using ll = long long;

const int MAXN = 200000 + 5;
const int LOG = 20; // vì 2^18 < 2e5 < 2^19

int n, q;
ll x[MAXN];

// pref[i] = x[1] + x[2] + ... + x[i]
ll pref[MAXN];

// nxt[i] = vị trí đầu tiên j > i sao cho x[j] > x[i]
// Nếu không tồn tại thì nxt[i] = n + 1
int nxt[MAXN];

// up[k][i]:
// đi 2^k lần "next greater" bắt đầu từ i sẽ tới đâu
int up[LOG][MAXN];

// sum[k][i]:
// tổng prefix maximum trên các đoạn được đi qua
// tương ứng với việc nhảy 2^k lần
ll sum[LOG][MAXN];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> q;

    for (int i = 1; i <= n; i++) {
        cin >> x[i];
    }

    for (int i = 1; i <= n; i++) {
        pref[i] = pref[i - 1] + x[i];
    }

    stack<int> st;
    for (int i = n; i >= 1; i--) {
        while (!st.empty() && x[st.top()] <= x[i]) {
            st.pop();
        }
        if (st.empty()) {
            nxt[i] = n + 1;
        } else {
            nxt[i] = st.top();
        }
        st.push(i);
    }

    /*
        ============================================================
        BƯỚC 3: BINARY LIFTING
        ============================================================

        up[0][i] = nxt[i]

        up[1][i] = nxt[nxt[i]]
                   tức là đi 2 bước

        up[2][i] = đi 4 bước

        ...

        Công thức:
            up[k][i] = up[k-1][ up[k-1][i] ]

        Đồng thời ta lưu sum[k][i].

        Nếu nxt[i] = j thì:

            [i, j-1]

        có prefix maximum bằng x[i].

        Có (j-i) phần tử trong đoạn này.

        Vì vậy tổng prefix maximum của đoạn này là:

            x[i] * (j-i)

        Đây chính là sum[0][i].
    */

    for (int i = 1; i <= n; i++) {
        up[0][i] = nxt[i];

        // Nếu nxt[i] = n+1 thì đoạn [i, n]
        // có prefix maximum là x[i].
        int j = nxt[i];

        if (j <= n) {
            sum[0][i] = x[i] * (j - i);
        } else {
            sum[0][i] = x[i] * (n + 1 - i);
        }
    }
	    // =========================================================
    // RẤT QUAN TRỌNG:
    //
    // n+1 là SENTINEL.
    //
    // Một khi đã tới n+1 thì nhảy tiếp bao nhiêu lần
    // cũng vẫn phải là n+1.
    // =========================================================

    for (int k = 0; k < LOG; k++) {
        up[k][n + 1] = n + 1;
        sum[k][n + 1] = 0;
    }
    /*
        Xây các mức binary lifting.

        sum[k][i] = tổng prefix maximum khi đi
                    2^k lần next greater.
    */
    for (int k = 1; k < LOG; k++) {

        for (int i = 1; i <= n; i++) {

            int mid = up[k - 1][i];
            up[k][i] = up[k - 1][mid];
            sum[k][i] = sum[k - 1][i];

            if (mid <= n) {
                sum[k][i] += sum[k - 1][mid];
            }
        }
    }

    /*
        ============================================================
        BƯỚC 4: XỬ LÝ QUERY
        ============================================================

        Ta cần:

            answer =
                tổng prefix maximum trên [a,b]
                -
                tổng x[a..b]

        Ví dụ:

            x = 2 10 4 2

        prefix maximum:

            2 10 10 10

        Tổng prefix maximum:
            2 + 10 + 10 + 10

        Tổng mảng:
            2 + 10 + 4 + 2

        Hiệu:
            14

        ------------------------------------------------------------

        Ta bắt đầu tại pos = a.

        Nếu nxt[pos] <= b:

            [pos, nxt[pos)-1]

        là một đoạn mà prefix maximum bằng x[pos].

        Ta có thể nhảy qua nhiều next greater bằng binary lifting.

        Sau khi không thể nhảy tiếp, còn một đoạn cuối:

            [pos, b]

        Trong đoạn này không còn giá trị nào lớn hơn x[pos],
        nên toàn bộ prefix maximum đều bằng x[pos].
    */

    while (q--) {

        int a, b;
        cin >> a >> b;
        if (a == b) {
            cout << 0 << '\n';
            continue;
        }

        int pos = a;

        // Tổng các prefix maximum trong [a,b]
        ll sumPrefixMax = 0;

        /*
            Thử nhảy từ lớn xuống nhỏ.

            Ví dụ muốn nhảy 13 bước:

                8 + 4 + 1

            thì ta xử lý k từ lớn xuống nhỏ.

            Điều kiện:
                up[k][pos] <= b

            nghĩa là ta có thể đi hết 2^k bước
            mà vẫn chưa vượt quá query.
        */
        for (int k = LOG - 1; k >= 0; k--) {

            int to = up[k][pos];

            if (to <= b) {

                // Cộng tổng prefix maximum
                // của các đoạn mà ta vừa nhảy qua.
                sumPrefixMax += sum[k][pos];

                // Di chuyển tới vị trí mới.
                pos = to;
            }
        }

        /*
            Bây giờ không thể nhảy next greater tiếp nữa.

            Có nghĩa là:

                nxt[pos] > b

            nên trong đoạn:

                [pos, b]

            không có phần tử nào lớn hơn x[pos].

            Vì vậy prefix maximum trên toàn đoạn
            đều bằng x[pos].

            Số phần tử:
                b - pos + 1

            Tổng prefix maximum:
                x[pos] * (b-pos+1)
        */
        sumPrefixMax += x[pos] * (b - pos + 1);

        /*
            Tính tổng các phần tử ban đầu:

                x[a] + ... + x[b]

            bằng Prefix Sum trong O(1).
        */
        ll sumOriginal = pref[b] - pref[a - 1];

        ll answer = sumPrefixMax - sumOriginal;
        cout << answer << '\n';
    }

    return 0;
}