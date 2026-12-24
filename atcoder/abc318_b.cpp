#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    static bool cov[101][101];
    for (int i = 0; i < N; ++i) {
        int A, B, C, D; cin >> A >> B >> C >> D;
        for (int x = A; x < B; ++x)
            for (int y = C; y < D; ++y)
                cov[x][y] = true;
    }
    int area = 0;
    for (int x = 0; x < 100; ++x) for (int y = 0; y < 100; ++y) if (cov[x][y]) ++area;
    cout << area << "\n";
    return 0;
}
