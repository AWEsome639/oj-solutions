#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    for (int i = 0; i < N; ++i) {
        vector<int> nb;
        for (int j = 0; j < N; ++j) { int a; cin >> a; if (a == 1) nb.push_back(j + 1); }
        for (int k = 0; k < (int)nb.size(); ++k) { if (k) cout << ' '; cout << nb[k]; }
        cout << "\n";
    }
    return 0;
}
