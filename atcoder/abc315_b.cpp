#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int M;
    if (!(cin >> M)) return 0;
    vector<int> D(M);
    int total = 0;
    for (int i = 0; i < M; ++i) { cin >> D[i]; total += D[i]; }
    int mid = (total + 1) / 2;
    int pref = 0;
    for (int i = 0; i < M; ++i) {
        if (pref + D[i] >= mid) { cout << i + 1 << ' ' << mid - pref << "\n"; return 0; }
        pref += D[i];
    }
    return 0;
}
