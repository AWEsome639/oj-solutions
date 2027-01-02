#include <bits/stdc++.h>
using namespace std;

int main() {
    int N, M;
    string S, T;
    if (!(cin >> N >> M)) return 0;
    cin >> S >> T;
    vector<char> s(S.begin(), S.end());
    // candidate starts that could still match
    deque<int> q;
    vector<char> inq(N + 1, 0);
    for (int i = 0; i + M <= N; i++) { q.push_back(i); inq[i] = 1; }
    auto matchAt = [&](int i, int &cnt) -> bool {
        cnt = 0;
        for (int k = 0; k < M; k++) {
            if (s[i + k] == '#') continue;          // already unknown -> wildcard
            if (s[i + k] != T[k]) return false;
            cnt++;
        }
        return true;
    };
    while (!q.empty()) {
        int i = q.front(); q.pop_front(); inq[i] = 0;
        int cnt = 0;
        if (!matchAt(i, cnt)) continue;
        if (cnt == 0) continue;                      // nothing left to erase
        for (int k = 0; k < M; k++) s[i + k] = '#';
        int l = max(0, i - M + 1), r = min(N - M, i + M - 1);
        for (int j = l; j <= r; j++) if (!inq[j]) { inq[j] = 1; q.push_back(j); }
    }
    for (int i = 0; i < N; i++) if (s[i] != '#') { puts("No"); return 0; }
    puts("Yes");
    return 0;
}
