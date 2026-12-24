#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, C;
    if (!(cin >> N >> C)) return 0;
    vector<int> T(N);
    for (int i = 0; i < N; ++i) cin >> T[i];
    int candies = 1, last = T[0];
    for (int i = 1; i < N; ++i) {
        if (T[i] - last >= C) { ++candies; last = T[i]; }
    }
    cout << candies << "\n";
    return 0;
}
