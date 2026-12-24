#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<long long> X(N), Y(N);
    for (int i = 0; i < N; ++i) cin >> X[i] >> Y[i];
    for (int i = 0; i < N; ++i) {
        long long best = -1;
        int id = -1;
        for (int j = 0; j < N; ++j) {
            if (j == i) continue;
            long long dx = X[i] - X[j], dy = Y[i] - Y[j];
            long long d2 = dx * dx + dy * dy;
            if (d2 > best) { best = d2; id = j + 1; }
        }
        cout << id << "\n";
    }
    return 0;
}
