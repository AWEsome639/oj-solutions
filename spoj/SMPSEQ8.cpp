#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m;
    cin >> n;
    vector<int> S(n);
    long long sumS = 0, sumQ = 0;
    for(int i = 0; i < n; ++i) {
        cin >> S[i];
        sumS += S[i];
    }
    cin >> m;
    vector<int> Q(m);
    for(int i = 0; i < m; ++i) {
        cin >> Q[i];
        sumQ += Q[i];
    }
    vector<int>& out = (sumQ < sumS) ? S : Q;
    for(int i = 0; i < out.size(); ++i) {
        if(i) cout << ' ';
        cout << out[i];
    }
    cout << '\n';
    return 0;
}