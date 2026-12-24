#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    long long bestH = -1;
    int bestI = 1;
    for (int i = 1; i <= N; ++i) {
        long long h;
        cin >> h;
        if (h > bestH) { bestH = h; bestI = i; }
    }
    cout << bestI << "\n";
    return 0;
}
