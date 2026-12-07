#include <bits/stdc++.h>
using namespace std;

int nxt[200005];
int find(int x){ return nxt[x]==x ? x : nxt[x]=find(nxt[x]); }
long long a[200005];
int main(){
    long long n, m;
    cin >> n >> m;
    for(int i=1;i<=n;i++) cin >> a[i];
    int id = -1;
    bool ok = 0;
    for(int i=1;i<=n;i++){
        if(a[i] % m == 0){
            id = i;
            ok = 1;
        }
    }
    for(int i=1;i<=n;i++){
        if(ok) cout << abs(i - id) + 1 << " ";
        else cout << -1 << " ";
    }
}