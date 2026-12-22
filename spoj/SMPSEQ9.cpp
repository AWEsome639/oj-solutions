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
    if(sumQ * n < sumS * m) {
        for(int i = 0; i < n; ++i) {
            cout << S[i] << (i == n-1 ? '\n' : ' ');
        }
    } else {
        for(int i = 0; i < m; ++i) {
            cout << Q[i] << (i == m-1 ? '\n' : ' ');
        }
    }
    return 0;
}