#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <math.h>

#define ll long long
#define pii pair<int, int>
#define fi first 
#define se second
using namespace std;

const int MAXN = 2555;
const ll INF = 1e18;

struct Node {
    int u;
    int v;
    int w;

    Node () {
        u = v = w = 0;
    }

    Node (int u, int v, int w) {
        this->u = u;
        this->v = v;
        this->w = w;
    }
};

int n, m;
vector<Node> adj;
vector<int> rev[MAXN];

ll dist[MAXN];
int par[MAXN];



void solve() {
    cin >> n >> m;
    for (int i = 0; i < m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        adj.push_back(Node(u, v, w));
    }

    for (int i = 0; i <= n; i++) {
        dist[i] = 0;
        par[i] = -1;
    }
    int x = -1;

    for (int i = 0; i < n; i++) {
        x = -1;
        for (auto e: adj) {
            if (dist[e.v] > dist[e.u] + e.w) {
                dist[e.v] = dist[e.u] + e.w;
                par[e.v] = e.u;
                x = e.v;
            }
        }
    }

    if (x == -1) {
        cout << "NO\n";
    } else {
        for (int i = 0; i < n; i++) {
            x = par[x];
        }

        vector<int> cycle;
        for (int v = x; ; v = par[v]) {
            cycle.push_back(v);
            if (v == x && cycle.size() > 1) {
                break;
            }
        }
        reverse(cycle.begin(), cycle.end());

        cout << "YES\n";
        for (auto v: cycle) {
            cout << v << " ";
        }
        cout << "\n";
    }

}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    solve();

    return 0;
}