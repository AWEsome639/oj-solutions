#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int Q;
    if (!(cin >> Q)) return 0;
    vector<long long> A;
    for (int i = 0; i < Q; ++i) {
        int t; cin >> t;
        if (t == 1) { long long x; cin >> x; A.push_back(x); }
        else { int k; cin >> k; cout << A[A.size() - k] << "\n"; }
    }
    return 0;
}
