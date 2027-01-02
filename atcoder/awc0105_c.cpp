#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int N; string s; cin >> N >> s;
    vector<int> c(N);
    for (int i=0;i<N;i++) c[i] = (int)s[i];
    vector<int> pre(N+1, 0);
    for (int i=0;i<N;i++) pre[i+1] = pre[i] ^ c[i];
    long long good = 0;
    for (int k=1;k<=N-1;k++){
        int xl = pre[k];
        int xr = pre[N] ^ pre[k];
        bool ok = true;
        int prev = 0; // D_{i+1}, start 0
        for (int i=N-1;i>=0;i--){
            int a = c[i] ^ (i < k ? xr : xl);
            int d = prev;
            if (97 - a > d) d = 97 - a;
            if (d > 122 - a){ ok = false; break; }
            prev = d;
        }
        if (ok) good++;
    }
    cout << good << "\n";
    return 0;
}
