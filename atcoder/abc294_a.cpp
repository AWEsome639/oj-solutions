#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    bool first = true;
    for (int i = 0; i < N; ++i) {
        int a; cin >> a;
        if (a % 2 == 0) { if (!first) cout << ' '; cout << a; first = false; }
    }
    cout << "\n";
    return 0;
}
