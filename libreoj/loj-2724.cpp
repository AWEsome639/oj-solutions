#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<int> P(M);
    for (int i = 0; i < M; i++) cin >> P[i];

    vector<long long> diff(N + 2, 0);
    for (int j = 0; j + 1 < M; j++) {
        int a = P[j], b = P[j + 1];
        if (a > b) { int t = a; a = b; b = t; }
        diff[a] += 1;
        diff[b] -= 1;
    }

    long long ans = 0, cur = 0;
    for (int i = 1; i <= N - 1; i++) {
        cur += diff[i];
        long long A, B, C;
        cin >> A >> B >> C;
        long long paper = A * cur;
        long long card = C + B * cur;
        ans += (paper < card ? paper : card);
    }
    cout << ans << "\n";
    return 0;
}
